#pragma once
#include <string>
#include <vector>

struct GameSave {
    int level = 1;
    int lives = 3;

    std::vector<std::string> deposited;
};

class SaveManager {
    public:
        static bool save(const GameSave& save, const std::string& path = "savegame.json");
        static bool load(GameSave& save, const std::string& path = "savegame.json");
        static void erase(const std::string& path = "savegame.json");
};