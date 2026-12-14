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
#include <unordered_map>
#include "BodyComponent.h"
#include "SaveManager.h"
#include "LevelManager.h"
#include "UIManager.h"

class Engine : public b2ContactListener {
    private:
        enum class State {
            Menu,
            Playing,
            LevelComplete,
            GameComplete,
            GameOver
        };
        enum class Kind {
            Player,
            Mouse,
            Ingredient,
            Wall
        };
        struct Entity {
            std::unique_ptr<GameObject> object;
            Kind kind{};
            std::string name;

            int gridX{};
            int gridY{};
            int originX{};
            int originY{};
            float returnTimer{};
            float respawnTimer{};
            float repathTimer{};
            float wanderTimer{};
            int pathIndex{};

            std::vector<std::pair<int, int>> path;
            int targetX{};
            int targetY{};
        };
    
    
        SDL_Renderer* renderer{};
        AssetManager assets;
        b2World world;
        // Library objectLibrary;
        // SDL_Texture* backgroundTexture{};
        std::vector<std::string> grid;
        std::vector<std::unique_ptr<GameObject>> wallObjects;
        // std::vector<std::unique_ptr<GameObject>> pendingObjects;
        std::vector<Entity> entities;

        GameObject* player{};

        int playerGridX{};
        int playerGridY{};
        int bowlX{};
        int bowlY{};

        int tileSize = 64;
        int mapOffsetX = 160;
        int mapOffsetY = 130;

        int currentLevel = 1;
        int lives = 3;
        int carriedIndex = -1;

        std::vector<std::string> deposited;

        State state = State::Menu;

        bool hasContinue = false;
        bool playerCaught = false;

        Uint64 frameStartCounter{};
        Uint64 previousFrameCounter{};

        float deltaTime = 1.0f / 60.0f;
        std::string savePath = "savegame.json";

        void startNewGame();
        void continueGame();

        void loadLevel(int level, bool preserveProgress = false);
        void clearLevel();
        void restartLevel();
        void saveProgress();

        void createWall(float x, float y);

        Entity& createEntity(
            Kind kind,
            const std::string& name,
            int gx,
            int gy,
            SDL_Color color,
            int size = 34
        );

        void updatePlaying();
        void updateMice();
        void updateIngredients();
        void tryPickupIngredient();
        void tryDeposit();
        void handleCaught();
        void drawMap();
        void drawHUD();
        void drawMenu();

        void drawOverlay(
            const std::string& title,
            const std::vector<std::string>& lines
        );

        void drawText(
            const std::string& text,
            int x,
            int y,
            int scale,
            SDL_Color color
        );

        void drawCentered(
            const std::string& text,
            int y,
            int scale,
            SDL_Color color
        );

        std::pair<float, float> gridToWorld(int x, int y) const;
        std::pair<int, int> worldToGrid(float x, float y) const;

        bool nearTile(int gx, int gy, float distance = 32.0f) const;
        
        Entity* findEntity(GameObject* object);

        void setEntityPosition(Entity& entity, int gx, int gy);

        // bool showAABB{};
        // SDL_Rect queryRectangle{};
        // std::vector<GameObject*> queryHits;

        // bool rayHit{};
        // SDL_Point rayEnd{};

        // void spawnProjectile(float x, float y, float vx, float vy);

        // void runAABBQuery(float worldX, float worldY);
        // void runRaycast(float worldX, float worldY);
        // void drawPhysicsDebug();
        // void syncAllBodies();

        public:
            static View view;
            static int targetFPS;

            Engine(
                SDL_Renderer* renderer,
                const std::string& levelPath = "assets/level.yaml"
            );
            ~Engine() override;

            Engine(const Engine&) = delete;
            Engine& operator=(const Engine&) = delete;

            // void loadLevel(const std::string& levelPath);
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
