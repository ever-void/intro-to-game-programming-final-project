#pragma once
#include <SDL.h>
#include <string>
#include <vector>

class UIManager {
    public:
        void drawHUD(
            SDL_Renderer* renderer,
            int level, 
            int lives,
            const std::vector<std::string>& required,
            const std::vector<std::string>& deposited
        );

        void drawMessage(
            SDL_Renderer* renderer,
            const std::string& message
        );
};