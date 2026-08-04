#include "Pipe.h"
#include <cstdlib>

Pipe::Pipe(int screenWidth)
    : x(screenWidth),
      screenWidth(screenWidth),
      width(80),
      gapCenterY(300),
      gapHeight(180),
      speed(4.0f)
{
}

void Pipe::update()
{
    x -= speed;
}

void Pipe::render(SDL_Renderer* renderer)
{
    SDL_Rect topPipe;
    topPipe.x = static_cast<int>(x);
    topPipe.y = 0;
    topPipe.w = width;
    topPipe.h = gapCenterY - gapHeight / 2;

    SDL_Rect bottomPipe;
    bottomPipe.x = static_cast<int>(x);
    bottomPipe.y = gapCenterY + gapHeight / 2;
    bottomPipe.w = width;
    bottomPipe.h = 600 - bottomPipe.y;

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

    SDL_RenderFillRect(renderer, &topPipe);
    SDL_RenderFillRect(renderer, &bottomPipe);
}

void Pipe::reset()
{
    x = screenWidth;
}
bool Pipe::isOffScreen()
{
    return x + width < 0;
}
