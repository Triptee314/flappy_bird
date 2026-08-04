#include "Bird.h"
Bird::Bird()
    : x(100),
      y(250),
      width(40),
      height(30),
      velocity(0),
      gravity(0.5f),
      jumpStrength(10.0f)
{
}

void Bird::jump()
{
    velocity = -jumpStrength;
}

void Bird::update()
{
    velocity += gravity;
    y += velocity;
    if (y < 0)
{
    y = 0;
    velocity = 0;
}

if (y + height > 600)
{
    y = 600 - height;
    velocity = 0;
}
}
void Bird::render(SDL_Renderer* renderer)
{
    
    SDL_Rect birdRect;
    birdRect.x = static_cast<int>(x);
    birdRect.y = static_cast<int>(y);
    birdRect.w = width;
    birdRect.h = height;

    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);

    SDL_RenderFillRect(renderer, &birdRect);
}