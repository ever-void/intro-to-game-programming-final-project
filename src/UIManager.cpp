#include "UIManager.h"
#include <algorithm>

void UIManager::drawHUD(
    SDL_Renderer* renderer,
    int level, 
    int lives,
    const std::vector<std::string>& required,
    const std::vector<std::string>& deposited
) {
    SDL_SetRenderDrawColor(renderer, 35, 35, 35, 230);
    SDL_Rect panel(0, 0, 1280, 65);
    SDL_RenderFillRect(renderer, &panel);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_Rect levelIndicator {
        20, 20, level * 35, 12
    };

    SDL_RenderFillRect(renderer, &levelIndicator);

    for (int i = 0; i < 3; i++) {
        if (i < lives) {
            SDL_SetRenderDrawColor(renderer, 220, 60, 90, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
        }
        SDL_Rect heart {
            200 + i * 30, 18, 20, 20
        };
        SDL_RenderFillRect(renderer, &heart);
    }
    for (size_t i= 0; i < required.size(); i++) {
        bool complete = std::find(
            deposited.begin(),
            deposited.end(),
            required[i]
        ) != deposited.end();

        if (complete) {
            SDL_SetRenderDrawColor(renderer, 60, 210, 100, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 180, 180, 180, 255);
        }
        SDL_Rect ingredient {600 + static_cast<int>(i) * 45, 18, 28, 28};

        SDL_RenderFillRect(renderer, &ingredient);
    }
}

void UIManager::drawMessage(
    SDL_Renderer* renderer,
    const std::string& message
) {
    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 230);
    SDL_Rect panel {
        290, 260, 700, 200
    };

    SDL_RenderFillRect(renderer, &panel);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_Rect indicator {
        430, 335, 
        static_cast<int>(message.length()) * 8,
        12
    };

    SDL_RenderFillRect(renderer, &indicator);
}