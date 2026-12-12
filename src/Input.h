#pragma once
#include <SDL.h>

class Input {

private:
    inline static bool keys[SDL_NUM_SCANCODES]{};
    inline static bool pressedKeys[SDL_NUM_SCANCODES]{};

public:
    static void beginFrame() {
        for (int i = 0; i < SDL_NUM_SCANCODES; ++i) {
            pressedKeys[i] = false;
        }
    }

    static void processEvent(const SDL_Event& event) {

        if (event.type == SDL_KEYDOWN) {
            SDL_Scancode key = event.key.keysym.scancode;

            if (key >= 0 && key < SDL_NUM_SCANCODES) {
                if (!event.key.repeat) {
                    pressedKeys[key] = true;
                }

                keys[key] = true;
            }
        }

        if (event.type == SDL_KEYUP) {
            SDL_Scancode key = event.key.keysym.scancode;

            if (key >= 0 && key < SDL_NUM_SCANCODES) {
                keys[key] = false;
            }
        }
    }

    static bool down(SDL_Scancode key) {
        return keys[key];
    }

    static bool justPressed(SDL_Scancode key) {
        return pressedKeys[key];
    }
        };