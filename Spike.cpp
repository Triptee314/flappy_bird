#include "Spike.h"

Spike::Spike(float startX, float startY)
    : x(startX),
      y(startY),
      width(30),
      height(30),
      speed(3.0f),
      passed(false)
{
}

void Spike::update()
{
    x -= speed;
}

void Spike::render(SDL_Renderer* renderer)
{
    int px = static_cast<int>(x);
    int py = static_cast<int>(y);

    // Cloud color
    SDL_SetRenderDrawColor(renderer, 245, 245, 245, 255);

    // Main body
    SDL_Rect body = {
        px + 5,
        py + 10,
        40,
        20
    };

    // Left bump
    SDL_Rect left = {
        px,
        py + 15,
        20,
        15
    };

    // Middle bump
    SDL_Rect middle = {
        px + 12,
        py,
        25,
        25
    };

    // Right bump
    SDL_Rect right = {
        px + 30,
        py + 12,
        20,
        18
    };

    SDL_RenderFillRect(renderer, &body);
    SDL_RenderFillRect(renderer, &left);
    SDL_RenderFillRect(renderer, &middle);
    SDL_RenderFillRect(renderer, &right);
}



bool Spike::collidesWith(const SDL_Rect& birdRect)
{
    SDL_Rect spikeRect;

    spikeRect.x = static_cast<int>(x);
    spikeRect.y = static_cast<int>(y);
    spikeRect.w = width;
    spikeRect.h = height;

    return SDL_HasIntersection(&birdRect, &spikeRect);
}

bool Spike::isOffScreen() const
{
    return x + width < 0;
}

float Spike::getX() const
{
    return x;
}

int Spike::getWidth() const
{
    return width;
}
bool Spike::hasPassed() const
{
    return passed;
}

void Spike::setPassed()
{
    passed = true;
}

void Spike::reset(float newX)
{
    x = newX;
    passed = false;
}