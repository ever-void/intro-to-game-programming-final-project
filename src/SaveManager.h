#pragma once
#include <string>
#include <vector>

struct GameSave {
    int currentLevel = 1;
    int remainingLives = 3;

    std::vector<std::string> depositedIngredients;
    std::string gameProgress = "not_started";
};

class SaveManager {
    static bool save(const GameSave& data, const std::string& filename = "saves/save.json");
    static bool load(GameSave& data, const std::string& filename = "saves/save.json");
    static void reset(const std::string& filename = "saves/save.json");
};