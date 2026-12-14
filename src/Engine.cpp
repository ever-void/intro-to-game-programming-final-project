#include "Engine.h"
#include "BodyComponent.h"
#include "SpriteComponent.h"
#include "ControllerComponent.h"
#include "Input.h"
#include "Pathfinding.h"
#include <yaml-cpp/yaml.h>
#include <stdexcept>
#include <utility>
#include <SDL_image.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <array>
#include <cctype>
#include <limits>
#include <unordered_map>

namespace {
    constexpr float PIXELS_PER_METER = 50.0f;
    constexpr int SCREEN_WIDTH = 1280;
    constexpr int SCREEN_HEIGHT = 720;

    // class AABBCallback : public b2QueryCallback {
    // public:
    //     std::vector<GameObject*> found;

    //     bool ReportFixture(b2Fixture* fixture) override {
    //         auto* object = reinterpret_cast<GameObject*>(
    //             fixture->GetBody()->GetUserData().pointer
    //         );

    //         if (object) {
    //             found.push_back(object);
    //         }

    //         return true;
    //     }
    // };

    // class RaycastCallback : public b2RayCastCallback {
    // public:
    //     bool hit{};
    //     b2Vec2 point{};

    //     float ReportFixture(
    //         b2Fixture* fixture, 
    //         const b2Vec2& hitPoint, 
    //         const b2Vec2&, 
    //         float fraction
    //     ) override {
    //         hit = true;
    //         point = hitPoint;

    //         return fraction;
    //     }
    // };


}

View Engine::view{
    640.0f,
    360.0f,
    1280,
    720
};

int Engine::targetFPS = 60;

Engine::Engine(
    SDL_Renderer* renderer, 
    const std::string& levelPath)
    : renderer(renderer), 
    assets(renderer), 
    world(b2Vec2(0.0f, 0.0f))
{
    
    world.SetContactListener(this);
    
    assets.loadFromJson("assets/assets.json");

    GameSave save;
    hasContinue = SaveManager::load(save, savePath);
    // backgroundTexture = assetManager.getTexture("background");

    previousFrameCounter = SDL_GetPerformanceCounter();

    loadLevel(1);
}

Engine::~Engine() {
    world.SetContactListener(nullptr);
}

std::pair<float, float>
Engine::gridToWorld(int x, int y) const {
    return {
        float(mapOffsetX + x * tileSize + tileSize / 2),
        float(mapOffsetY + y * tileSize + tileSize / 2)
    };
}
std::pair<int, int>
Engine::worldToGrid(float x, float y) const {
    return {
        int((x - mapOffsetX) / tileSize),
        int((y - mapOffsetY) / tileSize)
    };
}

void Engine::createWall(float x, float y) {
    auto object = std::make_unique<GameObject>();
    object->add<BodyComponent>(
        world,
        x,
        y,
        float(tileSize),
        float(tileSize),
        b2_staticBody,
        0.0f
    );
    wallObjects.push_back(std::move(object));
}

Engine::Entity& Engine::createEntity(
    Kind kind,
    const std::string& name,
    int gx,
    int gy,
    SDL_Color color,
    int size
) {
    auto object = std::make_unique<GameObject>();
    auto [x, y] = gridToWorld(gx, gy);
    const int scaledSize = std::max(
        1,
        static_cast<int>(std::lround(size * (tileSize / 64.0f)))
    );
    auto& body = object -> add<BodyComponent>(
        world,
        x,
        y,
        float(scaledSize),
        float(scaledSize),
        kind == Kind::Ingredient
            ? b2_staticBody : b2_dynamicBody,
        1.0f,
        kind == Kind::Ingredient
    );

    if (kind == Kind::Player) {
        object -> add<ControllerComponent>(210.0f);
    }
    std::string textureName = name;

    object -> add<SpriteComponent>(
        renderer,
        assets.getTexture(textureName),
        color,
        size,
        size
    );

    Entity entity;

    entity.object = std::move(object);
    entity.kind = kind;
    entity.name = name;
    entity.gridX = gx;
    entity.gridY = gy;
    entity.originX = gx;
    entity.originY = gy;

    entities.push_back(std::move(entity));

    (void)body;
    return entities.back();

}

void Engine::clearLevel() {
    entities.clear();
    wallObjects.clear();
    player = nullptr;
    carriedIndex = -1;
    grid.clear();
}

void Engine::startNewGame() {
    SaveManager::erase(savePath);
    currentLevel = 1;
    lives = 3;

    deposited.clear();
    loadLevel(1);
    state = State::Playing;
}

void Engine::continueGame() {
    GameSave save;
    if (!SaveManager::load(save, savePath)) {
        startNewGame();
        return;
    }

    currentLevel = save.level;
    lives = save.lives;
    deposited = save.deposited;
    loadLevel(currentLevel, true);
    state = lives <= 0
        ? State::GameOver
        : State::Playing;
}

void Engine::restartLevel() {
    lives = 3;
    deposited.clear();
    carriedIndex = -1;
    loadLevel(currentLevel);
    state = State::Playing;
}

void Engine::saveProgress() {
    GameSave save;
    save.level = currentLevel;
    save.lives = lives;
    save.deposited = deposited;
    SaveManager::save(save, savePath);
    hasContinue = true;
}

void Engine::loadLevel(int level, bool preserve) {
    clearLevel();
    currentLevel = level;
    YAML::Node root = YAML::LoadFile(
        level == 1
            ? "assets/level1.yaml"
            : "assets/level2.yaml"
    );
    YAML::Node lv = root["Level"];
    tileSize = lv["TileSize"].as<int>(64);
    
    for (auto row : lv["Map"]) {
        grid.push_back(row.as<std::string>());
    }
    mapOffsetX = (SCREEN_WIDTH - int(grid[0].size()) * tileSize) / 2;
    mapOffsetY = 130;

    auto playerNode = lv["Player"];
    playerGridX = playerNode["x"].as<int>();
    playerGridY = playerNode["y"].as<int>();

    auto bowl = lv["Bowl"];
    bowlX = bowl["x"].as<int>();
    bowlY = bowl["y"].as<int>();

    for (int y = 0; y < (int)grid.size(); ++y) {
        for (int x = 0; x < (int)grid[y].size(); ++x) {
            if (grid[y][x] == '#' || grid[y][x] == 'I') {
                auto [wx, wy] = gridToWorld(x, y);
                createWall(wx, wy);
            }
        }
    }

    auto& playerEntity = createEntity(
        Kind::Player,
        "player",
        playerGridX,
        playerGridY,
        {100, 190, 255, 255},
        34
    );
    player = playerEntity.object.get();

    YAML::Node ingredients = lv["Ingredients"];
    
    for (auto item : ingredients) {
        std::string name = item["type"].as<std::string>();
        std::transform(
            name.begin(),
            name.end(),
            name.begin(),
            [](unsigned char character) {
                return static_cast<char>(std::tolower(character));
            }
        );
        int x = item["x"].as<int>();
        int y = item["y"].as<int>();

        if (preserve && std::find(
            deposited.begin(),
            deposited.end(),
            name
        ) != deposited.end()
    ) {
        continue;
    }

    SDL_Color color = 
        name == "bread" ? SDL_Color{218, 160, 75, 255} 
            : name == "cheese" ? SDL_Color{255, 220, 55, 255} 
            : name == "milk" ? SDL_Color{235, 245, 255, 255}
            : name == "flour" ? SDL_Color{235, 220, 190, 255} : SDL_Color{255, 190, 55, 255};

        createEntity(
            Kind::Ingredient,
            name,
            x,
            y,
            color,
            25
        );

    }
    for (auto mouse : lv["Mice"]) {
        int x = mouse["x"].as<int>();
        int y = mouse["y"].as<int>();
        createEntity(
            Kind::Mouse,
            "mouse",
            x,
            y,
            {180, 180, 190, 255},
            32
        );
    }
    saveProgress();

}

void Engine::setEntityPosition(
    Entity& entity,
    int gx,
    int gy
) {
    auto [x, y] = gridToWorld(gx, gy);
    auto* body = entity.object -> get<BodyComponent>();

    if (!body) {
        return;
    }
    body -> getBody() -> SetTransform(
        {x / PIXELS_PER_METER,
        y / PIXELS_PER_METER},
        0
    );
    body -> setVelocity(0,0);
    body->x = x;
    body->y = y;
    entity.gridX = gx;
    entity.gridY = gy;
}

Engine::Entity* Engine::findEntity(GameObject* object) {
    for (auto& entity : entities) {
        if (entity.object.get() == object) {
            return &entity;
        }
    }
    return nullptr;
}

bool Engine::nearTile(
    int gx,
    int gy,
    float distance
) const {
    auto [x, y] = gridToWorld(gx, gy);
    auto* body = player ? player -> get<BodyComponent>() : nullptr;

    if (!body) {
        return false;
    }
    return std::hypot(
        body -> x - x,
        body -> y - y
    ) <= distance;
}

void Engine::tryPickupIngredient() {
    if (carriedIndex >= 0) {
        return;
    }
    auto* playerBody = player -> get<BodyComponent>();

    for (int i = 0; i < (int)entities.size(); ++i) {
        auto& entity = entities[i];
        if (entity.kind != Kind::Ingredient) {
            continue;
        }
        auto* body = entity.object -> get<BodyComponent>();
        if (!body || !body -> getBody() -> IsEnabled()) {
            continue;
        }
        if (std::hypot(
            playerBody -> x - body -> x,
            playerBody -> y - body -> y
        ) < (playerBody->getWidth() + body->getWidth()) * 0.5f + 6.0f
        ) {
            carriedIndex = i;
            entity.returnTimer = 0.0f;
            body -> getBody() -> SetEnabled(false);
            break;
        }
    }
}

void Engine::tryDeposit() {
    if (carriedIndex < 0) {
        return;
    }
    if (!nearTile(bowlX, bowlY, 42.0f)) {
        return;
    }

    auto& entity = entities[carriedIndex];
    deposited.push_back(entity.name);
    entities.erase(entities.begin() + carriedIndex);

    carriedIndex = -1;
    saveProgress();

    int total = currentLevel == 1 ? 2 : 3;

    if ((int)deposited.size() >= total) {
        if (currentLevel == 1) {
            state = State::LevelComplete;
            GameSave next;
            next.level = 2;
            next.lives = 3;

            SaveManager::save(next, savePath);
            hasContinue = true;
        } else {
            state = State::GameComplete;
            SaveManager::erase(savePath);
            hasContinue = false;
        }
    }
}

void Engine::updateMice() {
    auto* playerBody = player -> get<BodyComponent>();
    auto [px, py] = worldToGrid(playerBody -> x, playerBody -> y);

    for (auto& entity : entities) {
        if (entity.kind != Kind::Mouse) {
            continue;
        }
        auto* body = entity.object -> get<BodyComponent>();

        if (!body) {
            continue;
        }

        entity.repathTimer -= deltaTime;
        entity.wanderTimer -= deltaTime;

        bool chase = carriedIndex >= 0;

        int tx = entity.targetX;
        int ty = entity.targetY;

        if (chase) {
            tx = px;
            ty = py;
        } else if (entity.wanderTimer <= 0) {
            entity.wanderTimer = 2.4f;
            std::vector<std::pair<int, int>> candidates;
            for (
                int yy = 1;
                yy < (int)grid.size() - 1;
                ++yy
            ) {
                for (
                    int xx = 1;
                    xx < (int)grid[yy].size() - 1;
                    ++xx
                ) {
                    if (grid[yy][xx] == '.') {
                        candidates.push_back({xx, yy});
                    }
                }
            }
            if (!candidates.empty()) {
                auto candidate = candidates[
                    (
                        SDL_GetTicks() / 137 + 
                        int(&entity - &entities[0]) * 11
                    ) % candidates.size()
                ];
                tx = candidate.first;
                ty = candidate.second;
            }
            entity.repathTimer = 0;
        }
        if (entity.repathTimer <= 0 || (chase && (tx != entity.targetX || ty != entity.targetY))) {
            entity.repathTimer = chase ? 0.35f : -.9f;
            auto [gx, gy] = worldToGrid(body -> x, body -> y);
            entity.path = Pathfinding::findPath(
                grid,
                gx,
                gy,
                tx,
                ty
            );
            entity.pathIndex = entity.path.size() > 1 ? 1 : 0;
            entity.targetX = tx;
            entity.targetY = ty;
        }
        if (entity.pathIndex < (int)entity.path.size()) {
            auto [wx, wy] = gridToWorld(
                entity.path[entity.pathIndex].first,
                entity.path[entity.pathIndex].second
            );
            float dx = wx - body -> x;
            float dy = wy - body -> y;
            float dist = std::hypot(dx, dy);

            if (dist < 7) {
                ++entity.pathIndex;
            } else {
                body -> setVelocity(
                    dx / dist * (chase ? 118.0f : 65.0f),
                    dy / dist * (chase ? 118.0f : 65.0f)
                );
            }
        } else {
            body -> setVelocity(0, 0);
        }
    }
}

void Engine::updateIngredients() {
    for (int i = static_cast<int>(entities.size()) - 1; i >= 0; --i) {
        auto& entity = entities[i];
        if (entity.kind != Kind::Ingredient) {
            continue;
        }
        if (entity.returnTimer > 0) {
            entity.returnTimer -= deltaTime;
            if (entity.returnTimer <= 0) {
                auto* body = entity.object->get<BodyComponent>();
                if (body) {
                    body->getBody()->SetLinearVelocity({0.0f, 0.0f});
                    body->getBody()->SetAngularVelocity(0.0f);
                    body->getBody()->SetEnabled(false);
                    body->setType(b2_staticBody);
                    body->vx = 0.0f;
                    body->vy = 0.0f;
                }
                entity.respawnTimer = 2.0f;
            }
        } else if (entity.respawnTimer > 0.0f) {
            entity.respawnTimer -= deltaTime;
            if (entity.respawnTimer <= 0.0f) {
                if (auto* body = entity.object->get<BodyComponent>()) {
                    body->getBody()->SetLinearDamping(0.0f);
                    body->getBody()->SetFixedRotation(true);
                    for (
                        b2Fixture* fixture = body->getBody()->GetFixtureList();
                        fixture;
                        fixture = fixture->GetNext()
                    ) {
                        fixture->SetRestitution(0.0f);
                        fixture->SetSensor(true);
                    }
                    setEntityPosition(entity, entity.originX, entity.originY);
                    body->getBody()->SetEnabled(true);
                }
            }
        }
    }
}

void Engine::handleCaught() {
    if (!playerCaught) {
        return;
    }
    playerCaught = false;

    if (
        carriedIndex >= 0 &&
        carriedIndex < (int)entities.size()
    ) {
        auto& item = entities[carriedIndex];
        auto* body = item.object -> get<BodyComponent>();
        auto* playerBody = player -> get<BodyComponent>();
        float directionX = 1.0f;
        float directionY = -0.5f;
        float closestMouseDistance = std::numeric_limits<float>::max();

        for (auto& entity : entities) {
            if (entity.kind != Kind::Mouse) {
                continue;
            }

            auto* mouseBody = entity.object -> get<BodyComponent>();
            if (!mouseBody) {
                continue;
            }

            const float dx = playerBody->x - mouseBody->x;
            const float dy = playerBody->y - mouseBody->y;
            const float distance = std::hypot(dx, dy);
            if (distance > 0.0f && distance < closestMouseDistance) {
                closestMouseDistance = distance;
                directionX = dx / distance;
                directionY = dy / distance;
            }
        }

        const float dropOffset =
            (playerBody->getWidth() + body->getWidth()) * 0.5f + 6.0f;
        const float dropX = playerBody->x + directionX * dropOffset;
        const float dropY = playerBody->y + directionY * dropOffset;

        body -> getBody() -> SetEnabled(true);
        body -> setType(b2_dynamicBody);
        body -> getBody() -> SetTransform(
            {
                dropX / PIXELS_PER_METER,
                dropY / PIXELS_PER_METER
            },
            0
        );
        body->x = dropX;
        body->y = dropY;
        body -> getBody() -> SetLinearDamping(0.1f);
        body -> getBody() -> SetFixedRotation(false);
        body -> getBody() -> SetAngularVelocity(8.0f);
        for (
            b2Fixture* fixture = body->getBody()->GetFixtureList();
            fixture;
            fixture = fixture->GetNext()
        ) {
            fixture->SetRestitution(0.45f);
            fixture->SetSensor(false);
        }
        body -> setVelocity(directionX * 300.0f, directionY * 300.0f);
        item.returnTimer = 3.0f;
        carriedIndex = -1;
    }
    --lives;
    auto* playerBody = player -> get<BodyComponent>();
    auto [x, y] = gridToWorld(
        playerGridX,
        playerGridY
    );
    playerBody -> getBody() -> SetTransform(
        {
            x / PIXELS_PER_METER,
            y / PIXELS_PER_METER
        },
        0
    );
    playerBody -> setVelocity(0, 0);
    for (auto& entity : entities) {
        if (entity.kind == Kind::Mouse) {
            setEntityPosition(
                entity,
                entity.originX,
                entity.originY
            );
            entity.path.clear();
        }
    }
    saveProgress();
    if (lives <= 0) {
        state = State::GameOver;
    }
}

void Engine::updatePlaying() {
    if (Input::justPressed(SDL_SCANCODE_ESCAPE)) {
        state = State::Menu;
        return;
    }
    for (auto& entity: entities) {
        entity.object -> update();
    }
    updateMice();
    updateIngredients();

    if (Input::justPressed(SDL_SCANCODE_E)) {
        tryDeposit();
    }
    tryPickupIngredient();

    if (carriedIndex >= 0) {
        auto* playerBody = player -> get<BodyComponent>();
        auto* ingredientBody = entities[carriedIndex].object -> get<BodyComponent>();

        ingredientBody -> x = playerBody -> x;
        ingredientBody -> y = playerBody -> y;
    }
    world.Step(deltaTime, 8, 3);
    for (int i = 0; i < (int)entities.size(); ++i) {
        if (i != carriedIndex) {
            if (auto* body = entities[i].object -> get<BodyComponent>()) {
                body -> syncFromPhysics();
            }
        }
    }

    if (carriedIndex >= 0) {
        auto* playerBody = player -> get<BodyComponent>();
        for (auto& entity : entities) {
            if (entity.kind != Kind::Mouse) {
                continue;
            }

            auto* mouseBody = entity.object -> get<BodyComponent>();
            if (!mouseBody) {
                continue;
            }

            const float catchDistance =
                (playerBody->getWidth() + mouseBody->getWidth()) * 0.5f;
            if (std::hypot(
                playerBody->x - mouseBody->x,
                playerBody->y - mouseBody->y
            ) <= catchDistance) {
                playerCaught = true;
                break;
            }
        }
    }

    handleCaught();

}

// void Engine::loadLevel(const std::string& levelPath)
// {
//     YAML::Node yaml = YAML::LoadFile(levelPath);

//     if (!yaml["Level"] || !yaml["Level"]["Objects"])
//     {
//         throw std::runtime_error("Invalid level YAML: missing Level or Objects");
//     }

//     for (const YAML::Node& yamlNode : yaml["Level"]["Objects"])
//     {
//         std::string type = yamlNode["type"].as<std::string>();

//         spawnFunction spawnProjectile =
//             [this](float x, float y, float vx, float vy)
//             {
//                 this->spawnProjectile(x, y, vx, vy);
//             };

//         auto factory = objectLibrary.map.find(type);

//         if (factory == objectLibrary.map.end())
//         {
//             throw std::runtime_error("Unknown GameObject type: " + type);
//         }

//         auto object = factory->second(
//             yamlNode,
//             renderer,
//             assetManager,
//             spawnProjectile,
//             physicsWorld
//         );

//         if (type == "Player") {
//             player = object.get();
//         }

//         objects.push_back(std::move(object));
//     }
// }


// void Engine::spawnProjectile(float x, float y, float vx, float vy)
// {
//     auto projectile = std::make_unique<GameObject>();

//     auto& body = projectile->add<BodyComponent>(
//         physicsWorld,
//         x, 
//         y,
//         0.0f,
//         b2_dynamicBody,
//         18.0f,
//         18.0f
//     );

//     body.setVelocity(vx, vy);

//     projectile->add<SpriteComponent>(
//         renderer,
//         assetManager.getTexture("projectile"),
//         SDL_Color{255, 255, 0, 255},
//         18,
//         18
//     );

//     pendingObjects.push_back(std::move(projectile));
// }

// void Engine::runAABBQuery(float worldX, float worldY)
// {
//     constexpr float halfSize = 75.0f;
//     queryRectangle = {
        
//         static_cast<int>(worldX - halfSize),
//         static_cast<int>(worldY - halfSize),
//         static_cast<int>(halfSize * 2.0f),
//         static_cast<int>(halfSize * 2.0f)
//     };
    
//     b2AABB aabb;
//     aabb.lowerBound.Set(
//         (worldX - halfSize) / PIXELS_PER_METER, 
//         (worldY - halfSize) / PIXELS_PER_METER
//     );
//     aabb.upperBound.Set(
//         (worldX + halfSize) / PIXELS_PER_METER,
//         (worldY + halfSize) / PIXELS_PER_METER
//     );
//     AABBCallback callback;
//     physicsWorld.QueryAABB(&callback, aabb);
//     queryHits = std::move(callback.found);
//     showAABB = true;

//     std::cout << "AABB Query found " << queryHits.size() << " objects." << std::endl;
// }

// void Engine::runRaycast(float worldX, float worldY)
// {
//     if (!player) {
//         return;
//     }
//     BodyComponent* playerBody = player->get<BodyComponent>();
//     if (!playerBody) {
//         return;
//     }
//     b2Vec2 start(
//         playerBody->x / PIXELS_PER_METER,
//         playerBody->y / PIXELS_PER_METER
//     );
//     b2Vec2 end(
//         worldX / PIXELS_PER_METER,
//         worldY / PIXELS_PER_METER
//     );

//     RaycastCallback callback;
//     physicsWorld.RayCast(&callback, start, end);

//     rayHit = callback.hit;
//     if (rayHit) {
//         rayEnd = SDL_Point{
//             static_cast<int>(callback.point.x * PIXELS_PER_METER),
//             static_cast<int>(callback.point.y * PIXELS_PER_METER)
//         };
//     } else {
//         rayEnd = SDL_Point{
//             static_cast<int>(worldX),
//             static_cast<int>(worldY)
//         };
//     }

// }


// void Engine::syncAllBodies()
// {
//     for (auto& object : objects)
//     {
//         if (BodyComponent* body = object->get<BodyComponent>()) {
//             body->syncFromPhysics();
//         }
//     }
// }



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

    if (state == State::GameOver) {
        bool hasDroppedIngredients = false;
        for (const auto& entity : entities) {
            if (entity.kind == Kind::Ingredient &&
                (entity.returnTimer > 0.0f || entity.respawnTimer > 0.0f)) {
                hasDroppedIngredients = true;
                break;
            }
        }

        if (hasDroppedIngredients) {
            world.Step(deltaTime, 8, 3);
            for (auto& entity : entities) {
                if (entity.kind == Kind::Ingredient && entity.returnTimer > 0.0f) {
                    if (auto* body = entity.object->get<BodyComponent>()) {
                        body->syncFromPhysics();
                    }
                }
            }
            updateIngredients();
        }
    }

    if (state == State::Menu) {
        if (Input::justPressed(SDL_SCANCODE_RETURN)) {
            startNewGame();
        }
        if (Input::justPressed(SDL_SCANCODE_C) && hasContinue) {
            continueGame();
        }
    } else if (state == State::Playing) {
        updatePlaying();
    } else if (state == State::LevelComplete) {
        if (Input::justPressed(SDL_SCANCODE_RETURN)) {
            currentLevel = 2;
            lives = 3;
            deposited.clear();
            loadLevel(2);
            state = State::Playing;
        }
        if (Input::justPressed(SDL_SCANCODE_R)) {
            restartLevel();
        }
        if (Input::justPressed(SDL_SCANCODE_M)) {
            state = State::Menu;
        }
    } else if (state == State::GameComplete) {
        if (Input::justPressed(SDL_SCANCODE_R)) {
            restartLevel();
        }
        if (Input::justPressed(SDL_SCANCODE_N)) {
            startNewGame();
        }
        if (Input::justPressed(SDL_SCANCODE_M)) {
            state = State::Menu;
        }
    } else if (state == State::GameOver) {
        if (Input::justPressed(SDL_SCANCODE_R)) {
            restartLevel();
        }
        if (Input::justPressed(SDL_SCANCODE_M)) {
            state = State::Menu;
        }
    }
}
    // int mouseX = 0;
    // int mouseY = 0;
    // SDL_GetMouseState(&mouseX, &mouseY);

    // const float worldMouseX = mouseX + view.getCenterX() - 640.0f;
    // const float worldMouseY = mouseY + view.getCenterY() - 360.0f;

    // runRaycast(worldMouseX, worldMouseY);

    // if (Input::justPressed(SDL_SCANCODE_Q)) {
    //     runAABBQuery(worldMouseX, worldMouseY);
    // }

    // for (auto& object : objects)
    // {
    //     object->update();
    // }

    // for (auto& object : pendingObjects)
    // {
    //     objects.push_back(std::move(object));
    // }
    // pendingObjects.clear();

    // physicsWorld.Step(
    //     1.0f / 60.0f,
    //     8,
    //     3
    // );

    // syncAllBodies();

    // if (player) {
    //     if (BodyComponent* playerBody = player->get<BodyComponent>()) {
    //         view.setCenter(playerBody->x, playerBody->y);
    //     }
    // }
// }

void Engine::BeginContact(b2Contact* contact)
{ 
    auto* a = reinterpret_cast<GameObject*>(
        contact->GetFixtureA()->GetBody()->GetUserData().pointer
    );
    auto* b = reinterpret_cast<GameObject*>(
        contact->GetFixtureB()->GetBody()->GetUserData().pointer
    );

    Entity* entityA = findEntity(a);
    Entity* entityB = findEntity(b);

    if (
        carriedIndex >= 0 && entityA && entityB && (
            (entityA -> kind == Kind::Player && entityB -> kind == Kind::Mouse) ||
            (entityB -> kind == Kind::Player && entityA -> kind == Kind::Mouse)
        )
    ) {
        playerCaught = true;
    }

    // if (first && second) {
    //     std::cout << "Collision detected between objects"<< std::endl;
    // }
}


// void Engine::drawPhysicsDebug()
// {
//     if (showAABB) {
//         SDL_Rect screenRect = view.worldToScreen(queryRectangle);
//         SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
//         SDL_RenderDrawRect(renderer, &screenRect);

//         for (GameObject* object : queryHits) {
//             if (!object) {
//                 continue;
//             }
//             BodyComponent* body = object->get<BodyComponent>();
//             if (!body) {
//                 continue;
//             }
//             SDL_Rect outline = {
//                 static_cast<int>(body->x - body->getWidth() * 0.5f),
//                 static_cast<int>(body->y - body->getHeight() * 0.5f),
//                 static_cast<int>(body->getWidth()),
//                 static_cast<int>(body->getHeight())
//             };
//             outline = view.worldToScreen(outline);

//             SDL_SetRenderDrawColor(renderer, 255, 220, 0, 255);
//             SDL_RenderDrawRect(renderer, &outline);
//         }
//     }
//     if (player) {
//         BodyComponent* body = player->get<BodyComponent>();
//         if (body) {
//             SDL_Point start = view.worldToScreen(
//                 body->x,
//                 body->y
//             );
//             SDL_Point end = view.worldToScreen(
//                 static_cast<float>(rayEnd.x),
//                 static_cast<float>(rayEnd.y)
//             );
//             SDL_SetRenderDrawColor(
//                 renderer, 
//                 rayHit ? 255 : 80,
//                 rayHit ? 70 : 220,
//                 70,
//                 255
//             );
//             SDL_RenderDrawLine(renderer, start.x, start.y, end.x, end.y);
//             SDL_Rect marker{
//                 end.x - 4,
//                 end.y - 4,
//                 8,
//                 8
//             };
//             SDL_RenderFillRect(renderer, &marker);
//         }
//     }
// }

void Engine::drawMap() {
    for (int y = 0; y < (int)grid.size(); ++y) {
        for (int x = 0; x < (int)grid[y].size(); ++x) {
            SDL_Rect rect{
                mapOffsetX + x * tileSize,
                mapOffsetY + y * tileSize,
                tileSize,
                tileSize
            };
            char tile = grid[y][x];
            SDL_Texture* texture = 
                tile == '#' ? assets.getTexture("wall") : 
                tile == 'I' ? assets.getTexture("island") : 
                assets.getTexture("floor");

                if (texture) {
                    SDL_RenderCopy(
                        renderer,
                        texture,
                        nullptr,
                        &rect
                    );
                } else {
                    if (tile == '#') {
                        SDL_SetRenderDrawColor(
                            renderer, 90, 75, 70, 255
                        );
                    } else if (tile == 'I') {
                        SDL_SetRenderDrawColor(
                            renderer, 205, 85, 60, 255
                        );
                    } else {
                        SDL_SetRenderDrawColor(
                            renderer, 205, 190, 165, 255
                        );
                    }
                    SDL_RenderFillRect(renderer, &rect);
                }
                SDL_SetRenderDrawColor(
                    renderer, 0, 0, 0, 35
                );
                SDL_RenderDrawRect(renderer, &rect);

        }
    }
    auto [bx, by] = gridToWorld(bowlX, bowlY);
    SDL_Rect bowl {
        int (bx - 18),
        int (by -14),
        36,
        28
    };
    if (assets.getTexture("bowl")) {
        SDL_RenderCopy(
            renderer,
            assets.getTexture("bowl"),
            nullptr,
            &bowl
        );
    } else {
        SDL_SetRenderDrawColor(
            renderer,
            120, 190, 210, 255
        );
        SDL_RenderFillRect(renderer, &bowl);
        SDL_SetRenderDrawColor(
            renderer,
            240, 250, 255, 255
        );
        SDL_RenderDrawRect(renderer, &bowl);
    }
}

void Engine::drawText(
    const std::string& text,
    int x,
    int y,
    int scale,
    SDL_Color color
) {
    SDL_SetRenderDrawColor(
        renderer,
        color.r,
        color.g,
        color.b,
        color.a
    );

    int cursor = x;
    for (char character : text) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 'a' + 'A');
        }

        const char* pattern = nullptr;
        switch (character) {
            case 'A': pattern = "01110" "10001" "10001" "11111" "10001" "10001" "10001"; break;
            case 'B': pattern = "11110" "10001" "10001" "11110" "10001" "10001" "11110"; break;
            case 'C': pattern = "01111" "10000" "10000" "10000" "10000" "10000" "01111"; break;
            case 'D': pattern = "11110" "10001" "10001" "10001" "10001" "10001" "11110"; break;
            case 'E': pattern = "11111" "10000" "10000" "11110" "10000" "10000" "11111"; break;
            case 'F': pattern = "11111" "10000" "10000" "11110" "10000" "10000" "10000"; break;
            case 'G': pattern = "01111" "10000" "10000" "10111" "10001" "10001" "01111"; break;
            case 'H': pattern = "10001" "10001" "10001" "11111" "10001" "10001" "10001"; break;
            case 'I': pattern = "11111" "00100" "00100" "00100" "00100" "00100" "11111"; break;
            case 'J': pattern = "00111" "00010" "00010" "00010" "10010" "10010" "01100"; break;
            case 'K': pattern = "10001" "10010" "10100" "11000" "10100" "10010" "10001"; break;
            case 'L': pattern = "10000" "10000" "10000" "10000" "10000" "10000" "11111"; break;
            case 'M': pattern = "10001" "11011" "10101" "10101" "10001" "10001" "10001"; break;
            case 'N': pattern = "10001" "11001" "10101" "10011" "10001" "10001" "10001"; break;
            case 'O': pattern = "01110" "10001" "10001" "10001" "10001" "10001" "01110"; break;
            case 'P': pattern = "11110" "10001" "10001" "11110" "10000" "10000" "10000"; break;
            case 'R': pattern = "11110" "10001" "10001" "11110" "10100" "10010" "10001"; break;
            case 'S': pattern = "01111" "10000" "10000" "01110" "00001" "00001" "11110"; break;
            case 'T': pattern = "11111" "00100" "00100" "00100" "00100" "00100" "00100"; break;
            case 'U': pattern = "10001" "10001" "10001" "10001" "10001" "10001" "01110"; break;
            case 'V': pattern = "10001" "10001" "10001" "10001" "10001" "01010" "00100"; break;
            case 'W': pattern = "10001" "10001" "10001" "10101" "10101" "10101" "01010"; break;
            case 'Y': pattern = "10001" "10001" "01010" "00100" "00100" "00100" "00100"; break;
            case '0': pattern = "01110" "10001" "10011" "10101" "11001" "10001" "01110"; break;
            case '1': pattern = "00100" "01100" "00100" "00100" "00100" "00100" "01111"; break;
            case '2': pattern = "01110" "10001" "00001" "01110" "10000" "10000" "11111"; break;
            case '3': pattern = "11110" "00001" "00001" "01110" "00001" "00001" "11110"; break;
            case '4': pattern = "10010" "10010" "10010" "11111" "00010" "00010" "00010"; break;
            case '5': pattern = "11111" "10000" "10000" "11110" "00001" "00001" "11110"; break;
            case '6': pattern = "01110" "10000" "10000" "11110" "10001" "10001" "01110"; break;
            case '7': pattern = "11111" "00001" "00010" "00100" "01000" "01000" "01000"; break;
            case '8': pattern = "01110" "10001" "10001" "01110" "10001" "10001" "01110"; break;
            case '9': pattern = "01110" "10001" "10001" "01111" "00001" "00001" "01110"; break;
            case '/': pattern = "00001" "00010" "00010" "00100" "01000" "01000" "10000"; break;
            case ':': pattern = "00000" "00100" "00100" "00000" "00100" "00100" "00000"; break;
            case '-': pattern = "00000" "00000" "00000" "11111" "00000" "00000" "00000"; break;
            default: pattern = nullptr; break;
        }

        if (pattern) {
            for (int row = 0; row < 7; ++row) {
                for (int column = 0; column < 5; ++column) {
                    if (pattern[row * 5 + column] == '1') {
                        SDL_Rect pixel{
                            cursor + column * scale,
                            y + row * scale,
                            scale,
                            scale
                        };
                        SDL_RenderFillRect(renderer, &pixel);
                    }
                }
            }
        }

        cursor += 6 * scale;
    }
}

void Engine::drawCentered(
    const std::string& text,
    int y,
    int scale,
    SDL_Color color
) {
    const int width = static_cast<int>(text.size()) * 6 * scale;
    drawText(text, (SCREEN_WIDTH - width) / 2, y, scale, color);
}

void Engine::drawHUD() {
    SDL_SetRenderDrawColor(
        renderer,
        30, 35, 45, 255
    );
    SDL_Rect panel{
        0, 0, 
        SCREEN_WIDTH,
        105
    };
    SDL_RenderFillRect(renderer, &panel);

    drawText(
        "COOKING CHAOS",
        28, 20, 3,
        {245, 225, 190, 255}
    );
    drawText(
        "LEVEL",
        650, 18, 2,
        {210, 220, 235, 255}
    );
    drawText(
        std::to_string(currentLevel),
        730, 18, 2,
        {255, 255, 255, 255}
    );
    drawText(
        "LIVES",
        850, 18, 2,
        {210, 220, 235, 255}
    );
    drawText(
        std::to_string(lives),
        930, 18, 2,
        {255, 255, 255, 255}
    );
    drawText(
        "RECIPE",
        1030, 18, 2,
        {210, 220, 235, 255}
    );
    drawText(
        std::to_string(deposited.size()) + (currentLevel == 1 ? "/2" : "/3"),
        1130, 18, 2,
        {255, 255, 255, 255}
    );
    drawText(
        currentLevel == 1 ? "RECIPE: GRILLED CHEESE" : "RECIPE: CAKE",
        28, 72, 2,
        {185, 200, 215, 255}
    );
    drawText(
        "WASD: MOVE  E: DEPOSIT  ESC: MENU",
        470, 72, 2,
        {185, 200, 215, 255}
    );
}


void Engine::drawOverlay(
    const std::string& title,
    const std::vector<std::string>& lines
) {
    SDL_SetRenderDrawBlendMode(
        renderer,
        SDL_BLENDMODE_BLEND
    );
    SDL_SetRenderDrawColor(
        renderer,
        10, 15, 25, 220
    );
    SDL_Rect box{
        260,
        190,
        760,
        340
    };
    SDL_RenderFillRect(renderer, &box);
    SDL_SetRenderDrawColor(
        renderer,
        220, 195, 155, 255
    );
    SDL_RenderDrawRect(renderer, &box);
    drawCentered(
        title,
        230,
        4,
        {255, 255, 175, 255}
    );
    int y = 320;

    for (auto& line : lines) {
        drawCentered(
            line,
            y,
            2,
            {235, 250, 245, 255}
        );
        y += 42;
    }
}

void Engine::drawMenu() {
    SDL_SetRenderDrawColor(
        renderer,
        32, 43, 52, 255
    );
    SDL_RenderClear(renderer);
    drawCentered(
        "COOKING CHAOS",
        170,
        6,
        {255, 220, 160, 255}
    );
    drawCentered(
        "ENTER - NEW GAME",
        360,
        3,
        {255, 255, 255, 255}
    );
    if (hasContinue) {
        drawCentered(
            "C - CONTINUE SAVED GAME",
            420,
            2,
            {170, 220, 255, 255}
        );
    }
    drawCentered(
        "CLOSE WINDOW TO QUIT",
        490,2, {200, 205, 215, 255}
    );
}


void Engine::draw()
{
    
    if (state == State::Menu) {
        drawMenu();
        SDL_RenderPresent(renderer);
        return;
    }
    
    SDL_SetRenderDrawColor(renderer, 20, 25, 30, 255);
    SDL_RenderClear(renderer);

    drawHUD();
    drawMap();

    for (int i = 0; i < (int)entities.size(); ++i) {
        if (i != carriedIndex) {
            auto* body = entities[i].object->get<BodyComponent>();
            if (!body || body->getBody()->IsEnabled()) {
                entities[i].object->draw();
            }
        }
    }
    if (carriedIndex >= 0 && carriedIndex < (int)entities.size()) {
        auto* body = player -> get<BodyComponent>();
        auto& held = entities[carriedIndex];
        SDL_Rect rect{
            int(body -> x - 12),
            int(body -> y - 32),
            24,
            20
        };
        if (assets.getTexture(held.name)) {
            SDL_RenderCopy(
                renderer,
                assets.getTexture(held.name),
                nullptr,
                &rect
            );
        } else {
            SDL_SetRenderDrawColor(
                renderer,
                255, 220, 80, 255
            );
            SDL_RenderFillRect(renderer, &rect);
        }
    }
    if (state == State::LevelComplete) {
        drawOverlay(
            "LEVEL 1 COMPLETE!",
            {
                "GREAT JOB - GRILLED CHEESE IS READY!",
                "ENTER _ CONTINUE TO LEVEL 2",
                "R - REPLAY LEVEL 1",
                "M - MAIN MENU"
            }
        );
    }
    if (state == State::GameComplete) {
        drawOverlay(
            "YOU WIN!",
            {
                "THE CAKE IS READY!",
                "R - REPLAY LEVEL 2",
                "N - REPLAY WHOLE GAME",
                "M - MAIN MENU"
            }
        );
    }
    if (state == State::GameOver) {
        drawOverlay(
            "OUT OF LIVES :(",
            {
                "THE MOUSE GOT YOUR INGREDIENTS!",
                "R - RESTART LEVEL",
                "M - MAIN MENU"
            }
        );
    }
    SDL_RenderPresent(renderer);
}

//     if (backgroundTexture) {
//         SDL_Rect backgroundDestination {0, 0, 1280, 720};
//         SDL_RenderCopy(
//             renderer,
//             backgroundTexture,
//             nullptr,
//             &backgroundDestination
//         );
//     }

//     for (auto& object : objects)
//     {
//         object->draw();
//     }

//     drawPhysicsDebug();

//     SDL_RenderPresent(renderer);
// }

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
