#include "ExtraLife.h"
#include "Game.h"

ExtraLife::ExtraLife(float startX, float startY)
    : x(startX),
      y(startY),
      width(40),
      height(40),
      speed(3.0f)
{
}

void ExtraLife::update()
{
    x -= speed;
}
// void ExtraLife::render(SDL_Renderer* renderer)
// {
//     SDL_Rect rect;

//     rect.x = static_cast<int>(x);
//     rect.y = static_cast<int>(y);
//     rect.w = width;
//     rect.h = height;

//     SDL_SetRenderDrawColor(renderer, 255, 0, 100, 255);

//     SDL_RenderFillRect(renderer, &rect);
// }


void ExtraLife::render(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    int px = static_cast<int>(x);
    int py = static_cast<int>(y);

    SDL_Rect r1 = {px + 5,  py,      10, 5};
    SDL_Rect r2 = {px + 15, py,      10, 5};

    SDL_Rect r3 = {px,      py + 5,  30, 5};

    SDL_Rect r4 = {px + 5,  py + 10, 20, 5};

    SDL_Rect r5 = {px + 10, py + 15, 10, 5};

    SDL_RenderFillRect(renderer, &r1);
    SDL_RenderFillRect(renderer, &r2);
    SDL_RenderFillRect(renderer, &r3);
    SDL_RenderFillRect(renderer, &r4);
    SDL_RenderFillRect(renderer, &r5);
}

bool ExtraLife::collidesWith(const SDL_Rect& birdRect) const
{
    SDL_Rect rect;

    rect.x = static_cast<int>(x);
    rect.y = static_cast<int>(y);
    rect.w = width;
    rect.h = height;

    return SDL_HasIntersection(&birdRect, &rect);
}

bool ExtraLife::isOffScreen() const
{
    return x + width < 0;
}

void ExtraLife::collect(Game& game)
{
    game.addLife();
}

float ExtraLife::getX() const
{
    return x;
}