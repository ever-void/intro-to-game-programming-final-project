#include "Engine.h"
#include "BodyComponent.h"
#include "SpriteComponent.h"
#include "Input.h"

#include <yaml-cpp/yaml.h>
#include <stdexcept>
#include <utility>
#include <SDL_image.h>
#include <iostream>
#include <algorithm>
#include <cmath>


namespace {
    constexpr float PIXELS_PER_METER = 50.0f;

    class AABBCallback : public b2QueryCallback {
    public:
        std::vector<GameObject*> found;

        bool ReportFixture(b2Fixture* fixture) override {
            auto* object = reinterpret_cast<GameObject*>(
                fixture->GetBody()->GetUserData().pointer
            );

            if (object) {
                found.push_back(object);
            }

            return true;
        }
    };

    class RaycastCallback : public b2RayCastCallback {
    public:
        bool hit{};
        b2Vec2 point{};

        float ReportFixture(
            b2Fixture* fixture, 
            const b2Vec2& hitPoint, 
            const b2Vec2&, 
            float fraction
        ) override {
            hit = true;
            point = hitPoint;

            return fraction;
        }
    };


}

View Engine::view{
    640.0f,
    360.0f,
    1280,
    720
};

float Engine::deltaTime = 1.0f / 60.0f;
int Engine::targetFPS = 60;

Engine::Engine(
    SDL_Renderer* renderer, 
    const std::string& levelPath)
    : renderer(renderer), 
    assetManager(renderer), 
    physicsWorld(b2Vec2(0.0f, 0.0f)),
    objectLibrary(assetManager)
{
    
    physicsWorld.SetContactListener(this);
    
    assetManager.loadFromJson("assets/assets.json");

    backgroundTexture = assetManager.getTexture("background");

    previousFrameCounter = SDL_GetPerformanceCounter();

    loadLevel(levelPath);
}

Engine::~Engine() {
    physicsWorld.SetContactListener(nullptr);
}

void Engine::loadLevel(const std::string& levelPath)
{
    YAML::Node yaml = YAML::LoadFile(levelPath);

    if (!yaml["Level"] || !yaml["Level"]["Objects"])
    {
        throw std::runtime_error("Invalid level YAML: missing Level or Objects");
    }

    for (const YAML::Node& yamlNode : yaml["Level"]["Objects"])
    {
        std::string type = yamlNode["type"].as<std::string>();

        spawnFunction spawnProjectile =
            [this](float x, float y, float vx, float vy)
            {
                this->spawnProjectile(x, y, vx, vy);
            };

        auto factory = objectLibrary.map.find(type);

        if (factory == objectLibrary.map.end())
        {
            throw std::runtime_error("Unknown GameObject type: " + type);
        }

        auto object = factory->second(
            yamlNode,
            renderer,
            assetManager,
            spawnProjectile,
            physicsWorld
        );

        if (type == "Player") {
            player = object.get();
        }

        objects.push_back(std::move(object));
    }
}


void Engine::spawnProjectile(float x, float y, float vx, float vy)
{
    auto projectile = std::make_unique<GameObject>();

    auto& body = projectile->add<BodyComponent>(
        physicsWorld,
        x, 
        y,
        0.0f,
        b2_dynamicBody,
        18.0f,
        18.0f
    );

    body.setVelocity(vx, vy);

    projectile->add<SpriteComponent>(
        renderer,
        assetManager.getTexture("projectile"),
        SDL_Color{255, 255, 0, 255},
        18,
        18
    );

    pendingObjects.push_back(std::move(projectile));
}

void Engine::runAABBQuery(float worldX, float worldY)
{
    constexpr float halfSize = 75.0f;
    queryRectangle = {
        
        static_cast<int>(worldX - halfSize),
        static_cast<int>(worldY - halfSize),
        static_cast<int>(halfSize * 2.0f),
        static_cast<int>(halfSize * 2.0f)
    };
    
    b2AABB aabb;
    aabb.lowerBound.Set(
        (worldX - halfSize) / PIXELS_PER_METER, 
        (worldY - halfSize) / PIXELS_PER_METER
    );
    aabb.upperBound.Set(
        (worldX + halfSize) / PIXELS_PER_METER,
        (worldY + halfSize) / PIXELS_PER_METER
    );
    AABBCallback callback;
    physicsWorld.QueryAABB(&callback, aabb);
    queryHits = std::move(callback.found);
    showAABB = true;

    std::cout << "AABB Query found " << queryHits.size() << " objects." << std::endl;
}

void Engine::runRaycast(float worldX, float worldY)
{
    if (!player) {
        return;
    }
    BodyComponent* playerBody = player->get<BodyComponent>();
    if (!playerBody) {
        return;
    }
    b2Vec2 start(
        playerBody->x / PIXELS_PER_METER,
        playerBody->y / PIXELS_PER_METER
    );
    b2Vec2 end(
        worldX / PIXELS_PER_METER,
        worldY / PIXELS_PER_METER
    );

    RaycastCallback callback;
    physicsWorld.RayCast(&callback, start, end);

    rayHit = callback.hit;
    if (rayHit) {
        rayEnd = SDL_Point{
            static_cast<int>(callback.point.x * PIXELS_PER_METER),
            static_cast<int>(callback.point.y * PIXELS_PER_METER)
        };
    } else {
        rayEnd = SDL_Point{
            static_cast<int>(worldX),
            static_cast<int>(worldY)
        };
    }

}


void Engine::syncAllBodies()
{
    for (auto& object : objects)
    {
        if (BodyComponent* body = object->get<BodyComponent>()) {
            body->syncFromPhysics();
        }
    }
}



void Engine::update()
{
    frameStartCounter = SDL_GetPerformanceCounter();
    const Uint64 frequency = SDL_GetPerformanceFrequency();

    if (frequency != 0) {
        deltaTime = static_cast<float>(frameStartCounter - previousFrameCounter) / static_cast<float>(frequency);
    }
    previousFrameCounter = frameStartCounter;

    if (deltaTime > 0.1f) {
        deltaTime = 0.1f;
    }

    int mouseX = 0;
    int mouseY = 0;
    SDL_GetMouseState(&mouseX, &mouseY);

    const float worldMouseX = mouseX + view.getCenterX() - 640.0f;
    const float worldMouseY = mouseY + view.getCenterY() - 360.0f;

    runRaycast(worldMouseX, worldMouseY);

    if (Input::justPressed(SDL_SCANCODE_Q)) {
        runAABBQuery(worldMouseX, worldMouseY);
    }

    for (auto& object : objects)
    {
        object->update();
    }

    for (auto& object : pendingObjects)
    {
        objects.push_back(std::move(object));
    }
    pendingObjects.clear();

    physicsWorld.Step(
        1.0f / 60.0f,
        8,
        3
    );

    syncAllBodies();

    if (player) {
        if (BodyComponent* playerBody = player->get<BodyComponent>()) {
            view.setCenter(playerBody->x, playerBody->y);
        }
    }

}

void Engine::BeginContact(b2Contact* contact)
{
    GameObject* first = reinterpret_cast<GameObject*>(
        contact->GetFixtureA()->GetBody()->GetUserData().pointer
    );
    GameObject* second = reinterpret_cast<GameObject*>(
        contact->GetFixtureB()->GetBody()->GetUserData().pointer
    );

    if (first && second) {
        std::cout << "Collision detected between objects"<< std::endl;
    }
}

void Engine::drawPhysicsDebug()
{
    if (showAABB) {
        SDL_Rect screenRect = view.worldToScreen(queryRectangle);
        SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
        SDL_RenderDrawRect(renderer, &screenRect);

        for (GameObject* object : queryHits) {
            if (!object) {
                continue;
            }
            BodyComponent* body = object->get<BodyComponent>();
            if (!body) {
                continue;
            }
            SDL_Rect outline = {
                static_cast<int>(body->x - body->getWidth() * 0.5f),
                static_cast<int>(body->y - body->getHeight() * 0.5f),
                static_cast<int>(body->getWidth()),
                static_cast<int>(body->getHeight())
            };
            outline = view.worldToScreen(outline);

            SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
            SDL_RenderDrawRect(renderer, &outline);
        }
    }
    if (player) {
        BodyComponent* body = player->get<BodyComponent>();
        if (body) {
            SDL_Point start = view.worldToScreen(
                body->x,
                body->y
            );
            SDL_Point end = view.worldToScreen(
                static_cast<float>(rayEnd.x),
                static_cast<float>(rayEnd.y)
            );
            SDL_SetRenderDrawColor(
                renderer, 
                rayHit ? 255 : 80,
                rayHit ? 70 : 220,
                70,
                255
            );
            SDL_RenderDrawLine(renderer, start.x, start.y, end.x, end.y);
            SDL_Rect marker{
                end.x - 4,
                end.y - 4,
                8,
                8
            };
            SDL_RenderFillRect(renderer, &marker);
        }
    }
}

void Engine::draw()
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    if (backgroundTexture) {
        SDL_Rect backgroundDestination {0, 0, 1280, 720};
        SDL_RenderCopy(
            renderer,
            backgroundTexture,
            nullptr,
            &backgroundDestination
        );
    }

    for (auto& object : objects)
    {
        object->draw();
    }

    drawPhysicsDebug();

    SDL_RenderPresent(renderer);
}

void Engine::limitFrameRate() {
    const Uint64  frequency = SDL_GetPerformanceFrequency();

    if (frequency == 0 || targetFPS <= 0) {
        return;
    }

    const double targetFrameSeconds = 1.0 / static_cast<double>(targetFPS);
    const double elapsedSeconds = static_cast<double>(SDL_GetPerformanceCounter() - frameStartCounter) / static_cast<double>(frequency);
    const double remainingSeconds = targetFrameSeconds - elapsedSeconds;

    if (remainingSeconds > 0.0) {
        const Uint64 delayMs = static_cast<Uint32>(remainingSeconds * 1000.0);

        if (delayMs > 0) {
            SDL_Delay(delayMs);
        }
        while (static_cast<double>(SDL_GetPerformanceCounter() - frameStartCounter) / static_cast<double>(frequency) < targetFrameSeconds) {
            SDL_Delay(1);
        }
    }

}
