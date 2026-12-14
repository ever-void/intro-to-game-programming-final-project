#include "LevelManager.h"

int LevelManager::getCurrentLevel() const {
    return currentLevel;
}

void LevelManager::setCurrentLevel(int level) {
    if (level >= 1 && level <= 2)
        currentLevel = level;
}

std::string LevelManager::getLevelFile() const {
    if (currentLevel == 1)
        return "assets/level1.yaml";
    return "assets/level2.yaml";
}

void LevelManager::nextLevel() {
    if (currentLevel < 2)
        currentLevel++;
}

void LevelManager::restartLevel() {
    
}