#include "SaveManager.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <filesystem>
#include <iostream>

using json = nlohmann::json;

bool SaveManager::save(const GameSave& data, const std::string& filename) {
    
    try {
    
    std::filesystem::create_directories("saves");

    json file;
    file["currentLevel"] = data.currentLevel;
    file["remainingLives"] = data.remainingLives;
    file["depositedIngredients"] = data.depositedIngredients;
    file["gameProgress"] = data.gameProgress;

    std::ofstream output(filename);

    if (!output) {
        return false;
    }

    output << file.dump(4);
    return true;
}
    catch (const std::exception& e) {
        std::cerr << "Error saving game: " << e.what() << std::endl;
        return false;
    }
}

bool SaveManager::load(GameSave& data, const std::string& filename) {
    try {
        std::ifstream input(filename);

        if (!input) {
            return false;
        }

        json file;
        input >> file;

        data.currentLevel = file.value("currentLevel", 1);
        data.remainingLives = file.value("remainingLives", 3);
        data.depositedIngredients = file.value("depositedIngredients", std::vector<std::string>{});
        data.gameProgress = file.value("gameProgress", "not_started");

        if (data.currentLevel < 1 || data.currentLevel > 2 || data.remainingLives < 0 || data.remainingLives > 3) {
            return false;
        }

        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Error loading game: " << e.what() << std::endl;
        return false;
    }
}

void SaveManager::reset(const std::string& filename) {
    GameSave fresh;
    save(fresh, filename);
}