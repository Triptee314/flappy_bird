#include "Game.h"

Game::Game()
{
    window = nullptr;
    renderer = nullptr;
    running = false;
}

Game::~Game()
{
    if (renderer != nullptr)
    {
        SDL_DestroyRenderer(renderer);
    }

    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
    }

    SDL_Quit();
}

bool Game::init()
{

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        return false;
    }
    window = SDL_CreateWindow(
        "Flappy Bird",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        0);

    if (window == nullptr)
    {
        return false;
    }
    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr)
    {
        return false;
    }
    running = true;
    pipes.push_back(Pipe(800));
    pipes.push_back(Pipe(1100));
    pipes.push_back(Pipe(1400));

    return true;
}

void Game::run()
{
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_SPACE)
                {
                    bird.jump();
                }
            }
        }
        bird.update();
        for (auto &pipe : pipes)
        {
            pipe.update();
            if (pipe.isOffScreen())
            {
                pipe.reset();
            }
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

        SDL_RenderClear(renderer);

        bird.render(renderer);
        for (auto &pipe : pipes)
        {
            pipe.render(renderer);
        }
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
}