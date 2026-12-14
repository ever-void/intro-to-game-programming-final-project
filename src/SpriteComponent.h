#pragma once
#include "Component.h"
#include <SDL.h>


class SpriteComponent : public Component {
    private:
        SDL_Renderer* renderer{};
        SDL_Texture* texture{};
        SDL_Color color{};
        int width{};
        int height{};
    
    public:
        SpriteComponent(
            GameObject& parent, 
            SDL_Renderer* renderer, 
            SDL_Texture* texture,
            SDL_Color, 
            int, 
            int
        );

        // ~SpriteComponent() override = default;
        // SpriteComponent(const SpriteComponent&) = delete;
        // SpriteComponent& operator=(const SpriteComponent&) = delete;

        void update() override {};

        void draw() override;
        
        };
