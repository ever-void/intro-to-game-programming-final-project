#pragma once

#include "Object.h"
#include <memory>
#include <yaml-cpp/yaml.h>
#include "Library.h"
#include "AssetManager.h"
#include "View.h"
#include "GameObject.h"
#include <string>
#include <SDL.h>
#include <vector>
#include <box2d/box2d.h>


class Engine : public b2ContactListener {
    private:
        SDL_Renderer* renderer{};
        AssetManager assetManager;
        b2World physicsWorld;
        Library objectLibrary;
        SDL_Texture* backgroundTexture{};

        std::vector<std::unique_ptr<GameObject>> objects;
        std::vector<std::unique_ptr<GameObject>> pendingObjects;

        GameObject* player{};

        Uint64 frameStartCounter{};
        Uint64 previousFrameCounter{};

        bool showAABB{};
        SDL_Rect queryRectangle{};
        std::vector<GameObject*> queryHits;

        bool rayHit{};
        SDL_Point rayEnd{};

        void spawnProjectile(float x, float y, float vx, float vy);

        void runAABBQuery(float worldX, float worldY);
        void runRaycast(float worldX, float worldY);
        void drawPhysicsDebug();
        void syncAllBodies();

        public:
            static View view;
            static int targetFPS;
            static float deltaTime;

            Engine(SDL_Renderer* renderer, const std::string& levelPath);
            ~Engine() override;

            Engine(const Engine&) = delete;
            Engine& operator=(const Engine&) = delete;

            void loadLevel(const std::string& levelPath);
            void update();
            void draw();
            void limitFrameRate();

            void BeginContact(b2Contact* contact) override;
};


    // Library objectLibrary;
    // std::vector<std::unique_ptr<Object>> objects;

    // Engine();

    // Engine(const std::string& levelPath);

    // void loadLevel(const std::string& levelPath);
    // void update();
    // void draw();
