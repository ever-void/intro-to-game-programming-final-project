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

bool SaveManager::load(GameSave& save, const std::string& path) {
    try {
        std::ifstream input(path);

        if (!input) {
            return false;
        }

        json file;
        input >> file;

        save.level = file.value("level", 1);
        save.lives = file.value("lives", 3);
        save.deposited = file.value("deposited", std::vector<std::string>{});
            return 
                save.level >= 1 &&
                save.level <= 2 &&
                save.lives >= 0 &&
                save.lives <= 3;



        // save.gameProgress = file.value("gameProgress", "not_started");

        // if (data.currentLevel < 1 || data.currentLevel > 2 || data.remainingLives < 0 || data.remainingLives > 3) {
        //     return false;
        // }

        // return true;
    }
    catch (...) {
        return false;
    }
}

bool SaveManager::save(
    const GameSave& save,
    const std::string& path
) {
    try {
        json json = {
            {"level", save.level},
            {"lives", save.lives},
            {"deposited", save.deposited}
        };
        std::ofstream file(path);

        if (!file) {
            return false;
        }
        f << json.dump(4);
        return true;
    } catch (...) {
        return false;
    }
}

void SaveManager::erase(
    const std::string& path
) {
    std::error_code ec;
    std::filesystem::remove(path, ec);
}


// void SaveManager::reset(const std::string& filename) {
//     GameSave fresh;
//     save(fresh, filename);
// }