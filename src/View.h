#pragma once
#include <SDL.h>

class View {
    public:
        View(
            float centerX = 640.0f,
            float centerY = 360.0f,
            int screenWidth = 1280,
            int screenHeight = 720
        );

        void setCenter(float x, float y);

        float getCenterX() const;
        float getCenterY() const;

        SDL_Point worldToScreen(float x, float y) const;

        SDL_Rect worldToScreen(const SDL_Rect& worldRect) const;

    private:
        float centerX;
        float centerY;
        int screenWidth;
        int screenHeight;

};