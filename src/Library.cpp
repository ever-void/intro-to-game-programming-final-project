#include "Library.h"
#include "BodyComponent.h"
#include "SpriteComponent.h"
#include "ControllerComponent.h"
#include "BehaviorComponent.h"
#include <memory>

// #include "Player.h"
// #include "Crate.h"
// #include "Enemy.h"

Library::Library(AssetManager& assetManager)
{
    map["Player"] = 
        [&assetManager](const YAML::Node& yaml, SDL_Renderer* renderer, AssetManager&, spawnFunction spawnProjectile, b2World& world) {
        auto object = std::make_unique<GameObject>();
        auto body = yaml["Body"];
        object -> add<AttackBehaviorComponent>(spawnProjectile);
        object -> add<ControllerComponent>(240.0f);
        object -> add<BodyComponent>(
            world,
            body["x"].as<float>(640.0f), 
            body["y"].as<float>(360.0f), 
            body["angle"].as<float>(0.0f),
            b2_dynamicBody,
            45.0f,
            45.0f
        );

        object -> add<SpriteComponent>(
            renderer, 
            assetManager.getTexture("player"),
            SDL_Color{0, 150, 255, 255}, 
            45, 
            45
        );

        // object -> add<AttackBehaviorComponent>(spawnProjectile);

        return object;

        };

    map["Crate"] = 
        [&assetManager](const YAML::Node& yaml, SDL_Renderer* renderer, AssetManager&, spawnFunction spawnProjectile, b2World& world) {
        auto object = std::make_unique<GameObject>();
        auto body = yaml["Body"];
        object -> add<BodyComponent>(
            world,
            body["x"].as<float>(850.0f), 
            body["y"].as<float>(350.0f), 
            body["angle"].as<float>(0.0f),
            b2_dynamicBody,
            55.0f,
            55.0f
        );

        object -> add<SpriteComponent>(
            renderer, 
            assetManager.getTexture("crate"),
            SDL_Color{150, 90, 30, 255}, 
            45, 
            45
        );

        return object;

        };



    map["Enemy"] =
        [&assetManager](const YAML::Node& yaml, SDL_Renderer* renderer, AssetManager&, spawnFunction spawnProjectile, b2World& world) {
        auto object = std::make_unique<GameObject>();
        auto body = yaml["Body"];
        object -> add<PatrolBehaviorComponent>();
        object -> add<BodyComponent>(
            world,
            body["x"].as<float>(0.0f), 
            body["y"].as<float>(250.0f), 
            body["angle"].as<float>(0.0f),
            b2_staticBody,
            45.0f,
            45.0f
        );

        object -> add<SpriteComponent>(
            renderer, 
            assetManager.getTexture("enemy"),
            SDL_Color{255, 50, 50, 255}, 
            45, 
            45
        );

        return object;

        };


    };

