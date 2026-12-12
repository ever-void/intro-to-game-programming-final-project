#pragma once
#include "Component.h"
#include <SDL.h>


class SpriteComponent : public Component {
    private:
        SDL_Renderer* renderer{};
        SDL_Texture* texture{};
        SDL_Color fallbackcolor;
        int width;
        int height;
    
    public:
        SpriteComponent(
            GameObject& parent, 
            SDL_Renderer* renderer, 
            SDL_Texture* texture = nullptr,
            SDL_Color fallbackcolor = {255, 255, 255, 255}, 
            int width = 30, 
            int height = 30
        );

        ~SpriteComponent() override = default;
        SpriteComponent(const SpriteComponent&) = delete;
        SpriteComponent& operator=(const SpriteComponent&) = delete;

        void update() override;

        void draw() override;
        
        };
