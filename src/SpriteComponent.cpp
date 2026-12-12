#include "SpriteComponent.h"
#include "BodyComponent.h"
#include "GameObject.h"
#include "Engine.h"

SpriteComponent::SpriteComponent(
    GameObject& parent,
    SDL_Renderer* renderer,
    SDL_Texture* texture,
    SDL_Color fallbackcolor,
    int width,
    int height
)
    : Component(parent),
      renderer(renderer),
      texture(texture),
      fallbackcolor(fallbackcolor),
      width(width),
      height(height) {}

void SpriteComponent::update() {}

void SpriteComponent::draw() {
    BodyComponent* body =
        Parent().get<BodyComponent>();

    if (!body || !renderer) {
        return;
    }

    SDL_Rect worldDestination{
        static_cast<int>(body->x - width / 2.0f),
        static_cast<int>(body->y - height / 2.0f),
        width,
        height
    };

    SDL_Rect destination =
        Engine::view.worldToScreen(worldDestination);

    if (texture) {
        SDL_RenderCopyEx(
            renderer,
            texture,
            nullptr,
            &destination,
            body->angle,
            nullptr,
            SDL_FLIP_NONE
        );
    }
    else {
        SDL_SetRenderDrawColor(
            renderer,
            fallbackcolor.r,
            fallbackcolor.g,
            fallbackcolor.b,
            fallbackcolor.a
        );

        SDL_RenderFillRect(
            renderer,
            &destination
        );
    }
}