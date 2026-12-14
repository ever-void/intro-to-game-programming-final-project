
#define SDL_MAIN_HANDLED

#include <SDL.h>
#include <iostream>
#include <exception>

#include "Engine.h"
#include "Input.h"
#include <SDL_image.h>

int main()
{
    SDL_SetMainReady();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0)
    {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << '\n';
        return 1;
    }

    if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) != IMG_INIT_PNG) {
        std::cerr << "Images wouldn't work:" << IMG_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Cooking Chaos Demo",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,
        SDL_WINDOW_SHOWN
    );

    if (!window)
    {
        std::cerr << "SDL_CreateWindow Error: "
                  << SDL_GetError() << '\n';

        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer)
    {
        renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_SOFTWARE
        );
    }

    if (!renderer)
    {
        std::cerr << "SDL_CreateRenderer Error: "
                  << SDL_GetError() << '\n';

        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    try
    {
        // Engine engine(renderer, "assets/level.yaml");
        Engine engine(renderer);

        bool running = true;
        SDL_Event event;

        while (running)
        {
            Input::beginFrame();

            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    running = false;
                }

                Input::processEvent(event);
            }
            if (Input::justPressed(SDL_SCANCODE_ESCAPE)) {

            }

            engine.update();

            engine.draw();

            engine.limitFrameRate();
        }
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Game Error: " << exception.what() << '\n';

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();

        return 1;
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}