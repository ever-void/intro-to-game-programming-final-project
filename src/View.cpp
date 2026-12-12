#include "View.h"

View::View(
    float centerX,
    float centerY,
    int screenWidth,
    int screenHeight
) 
: centerX(centerX),
centerY(centerY),
screenWidth(screenWidth),
screenHeight(screenHeight) {

}

void View::setCenter(float x, float y) {
    centerX = x;
    centerY = y;
}

float View::getCenterX() const {
    return centerX;
}

float View::getCenterY() const {
    return centerY;
}

SDL_Point View::worldToScreen(float x, float y) const {
    return SDL_Point{
        static_cast<int>(x - centerX + screenWidth / 2.0f),
        static_cast<int>(y - centerY + screenHeight / 2.0f)
    };
}

SDL_Rect View::worldToScreen(const SDL_Rect& worldRect) const {
    SDL_Point topLeft = worldToScreen(
        static_cast<float>(worldRect.x),
        static_cast<float>(worldRect.y)
    );

    return SDL_Rect{
        topLeft.x,
        topLeft.y,
        worldRect.w,
        worldRect.h
    };

}