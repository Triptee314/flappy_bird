#include "Pipe.h"
#include <cstdlib>

Pipe::Pipe(float startX)
    : x(startX),
      width(80),
      gapCenterY(300),
      gapHeight(240),
      speed(2.5f),
      passed(false)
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

void Pipe::reset(float newX)
{
    x = newX;

    gapCenterY = 150 + rand() % 301;
    passed=false;
}

bool Pipe::isOffScreen() const
{
    return x + width < 0;
}

float Pipe::getX() const
{
    return x;
}

SDL_Rect Pipe::getTopRect() const
{
    SDL_Rect top;
    top.x = static_cast<int>(x);
    top.y = 0;
    top.w = width;
    top.h = gapCenterY - gapHeight / 2;
    return top;
}

SDL_Rect Pipe::getBottomRect() const
{
    SDL_Rect bottom;
    bottom.x = static_cast<int>(x);
    bottom.y = gapCenterY + gapHeight / 2;
    bottom.w = width;
    bottom.h = 600 - bottom.y;
    return bottom;
}
 
bool Pipe::hasPassed() const
{
    return passed;
}

void Pipe::setPassed()
{
    passed = true;
}



int Pipe::getWidth() const
{
    return width;
}

bool Pipe::collidesWith(const SDL_Rect& birdRect)
{
    SDL_Rect top = getTopRect();
    SDL_Rect bottom = getBottomRect();

    return SDL_HasIntersection(&birdRect, &top) ||
           SDL_HasIntersection(&birdRect, &bottom);
}

int Pipe::getGapCenterY() const
{
    return gapCenterY;
}

void Pipe::setGapCenterY(int y)
{
    gapCenterY = y;
}