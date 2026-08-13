#include "Coin.h"
#include "Game.h"

Coin::Coin(float startX, float startY)
    : x(startX),
      y(startY),
      size(25),
      speed(3.0f)
{
}

void Coin::update()
{
    x -= speed;
}

void Coin::render(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);

    int cx = static_cast<int>(x);
    int cy = static_cast<int>(y);

    SDL_Rect r1 = {cx + 8,  cy,      14, 4};

    SDL_Rect r2 = {cx + 4,  cy + 4,  22, 4};
    SDL_Rect r3 = {cx,      cy + 8,   30, 8};

    SDL_Rect r4 = {cx + 4,  cy + 16, 22, 4};
    SDL_Rect r5 = {cx + 8,  cy + 20, 14, 4};

    SDL_RenderFillRect(renderer, &r1);
    SDL_RenderFillRect(renderer, &r2);
    SDL_RenderFillRect(renderer, &r3);
    SDL_RenderFillRect(renderer, &r4);
    SDL_RenderFillRect(renderer, &r5);
}

bool Coin::isOffScreen() const
{
    return x + size < 0;
}

bool Coin::collidesWith(const SDL_Rect& birdRect) const
{
    SDL_Rect coinRect;

    coinRect.x = static_cast<int>(x);
    coinRect.y = static_cast<int>(y);
    coinRect.w = size;
    coinRect.h = size;

    return SDL_HasIntersection(&birdRect, &coinRect);
}

float Coin::getX() const
{
    return x;
}

void Coin::collect(Game& game)
{
    game.addScore();
}