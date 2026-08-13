#include "Game.h"
#include <iostream>
#include "MovingPipe.h"
#include "Spike.h"
#include "ExtraLife.h"

Game::Game()
{
    window = nullptr;
    renderer = nullptr;
    running = false;
    score = 0;
    coinTimer = 0;
    lives = 3;
    invincibleTimer = 0;
    gameOver = false;
}

Game::~Game()
{
    for (Obstacle *obstacle : obstacles)
    {
        delete obstacle;
    }

    for (PowerUp *powerUp : powerUps)
    {
        delete powerUp;
    }

    if (renderer != nullptr)
    {
        SDL_DestroyRenderer(renderer);
    }

    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
    }

    if (font != nullptr)
    {
        TTF_CloseFont(font);
    }

    TTF_Quit();

    SDL_Quit();
}

bool Game::init()
{

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        return false;
    }

    if (TTF_Init() == -1)
    {
        return false;
    }

    font = TTF_OpenFont(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        30);

    if (font == nullptr)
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

    if (!bird.loadTexture(renderer))
    {
        return false;
    }

    running = true;
    obstacles.push_back(new Pipe(800));
    obstacles.push_back(new MovingPipe(1100));
    obstacles.push_back(new Pipe(1400));
    obstacles.push_back(new Spike(1700, 350));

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

                if (!gameOver)
                {
                    if (event.key.keysym.sym == SDLK_SPACE)
                    {
                        bird.jump();
                    }
                }
                else
                {
                    if (event.key.keysym.sym == SDLK_r)
                    {
                        restart();
                    }
                }
            }
        }

        if (!gameOver)
        {

            if (invincibleTimer > 0)
            {
                invincibleTimer--;
            }
            bird.update();

            float rightMostX = obstacles[0]->getX();

            for (Obstacle *obstacle : obstacles)
            {
                if (obstacle->getX() > rightMostX)
                {
                    rightMostX = obstacle->getX();
                }
            }

            for (Obstacle *obstacle : obstacles)
            {
                obstacle->update();

                if (!obstacle->hasPassed() &&
                    obstacle->getX() + obstacle->getWidth() < bird.getRect().x)
                {
                    score++;

                    obstacle->setPassed();

                    std::cout << "Score : " << score << std::endl;
                }

                if (obstacle->isOffScreen())
                {
                    obstacle->reset(rightMostX + 300);
                    rightMostX += 300;
                }
            }

            SDL_Rect birdRect = bird.getRect();

            for (auto it = powerUps.begin(); it != powerUps.end();)
            {
                (*it)->update();

                if ((*it)->collidesWith(birdRect))
                {
                    (*it)->collect(*this);

                    delete *it;
                    it = powerUps.erase(it);
                }
                else if ((*it)->isOffScreen())
                {
                    delete *it;
                    it = powerUps.erase(it);
                }
                else
                {
                    ++it;
                }
            }

            if (birdRect.y < 0 ||
                birdRect.y + birdRect.h > 600)
            {
                gameOver = true;
            }

            // Collision
            for (Obstacle *obstacle : obstacles)
            {
                if (invincibleTimer == 0 &&
                    obstacle->collidesWith(birdRect))
                {
                    lives--;

                    std::cout << "Lives: " << lives << std::endl;

                    if (lives <= 0)
                    {
                        gameOver = true;
                    }
                    else
                    {
                        bird.reset();
                        invincibleTimer = 120;
                    }

                    break;
                }
            }

            coinTimer++;

            if (coinTimer >= 300)
            {
                int randomY = 150 + rand() % 300;

                int type = rand() % 5;

                if (type == 0)
                {
                    powerUps.push_back(
                        new ExtraLife(800, randomY));
                }
                else
                {
                    powerUps.push_back(
                        new Coin(800, randomY));
                }

                coinTimer = 0;
            }
        }

        SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);

        SDL_RenderClear(renderer);

        bird.render(renderer);

        for (Obstacle *obstacle : obstacles)
        {
            obstacle->render(renderer);
        }

        for (PowerUp *powerUp : powerUps)
        {
            powerUp->render(renderer);
        }
        SDL_Rect ground;
        ground.x = 0;
        ground.y = 550;
        ground.w = 800;
        ground.h = 50;

        SDL_SetRenderDrawColor(renderer, 139, 69, 19, 255);
        SDL_RenderFillRect(renderer, &ground);

        std::string scoreText = "Score: " + std::to_string(score);

        SDL_Color white = {255, 255, 255, 255};

        SDL_Surface *surface =
            TTF_RenderText_Solid(font,
                                 scoreText.c_str(),
                                 white);

        SDL_Texture *texture =
            SDL_CreateTextureFromSurface(renderer,
                                         surface);

        SDL_Rect textRect;

        textRect.x = 20;
        textRect.y = 20;

        textRect.w = surface->w;
        textRect.h = surface->h;

        SDL_RenderCopy(renderer,
                       texture,
                       nullptr,
                       &textRect);

        std::string livesText = "Lives: " + std::to_string(lives);

        SDL_Surface *livesSurface =
            TTF_RenderText_Solid(font,
                                 livesText.c_str(),
                                 white);

        SDL_Texture *livesTexture =
            SDL_CreateTextureFromSurface(renderer,
                                         livesSurface);

        SDL_Rect livesRect;

        livesRect.x = 650;
        livesRect.y = 20;

        livesRect.w = livesSurface->w;
        livesRect.h = livesSurface->h;

        SDL_RenderCopy(renderer,
                       livesTexture,
                       nullptr,
                       &livesRect);

        SDL_FreeSurface(livesSurface);
        SDL_DestroyTexture(livesTexture);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
}

void Game::restart()
{
    score = 0;

    gameOver = false;
    lives = 3;
    invincibleTimer = 0;
    bird.reset();

    obstacles.clear();
    coinTimer = 0;
    obstacles.push_back(new Pipe(800));
    obstacles.push_back(new MovingPipe(1100));
    obstacles.push_back(new Pipe(1400));
    obstacles.push_back(new Spike(1700, 350));
    for (PowerUp *powerUp : powerUps)
    {
        delete powerUp;
    }

    powerUps.clear();

    powerUps.push_back(new Coin(1000, 300));
}

void Game::addScore()
{
    score++;
}
void Game::addLife()
{
    lives++;
}