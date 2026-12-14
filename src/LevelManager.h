#pragma once
#include <string>

class LevelManager {
    private:
        int currentLevel = 1;
    public:
        int getCurrentLevel() const;
        void setCurrentLevel(int level);
        std::string getLevelFile() const;

        void nextLevel();
        void restartLevel();
};