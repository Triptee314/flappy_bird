#include "Bird.h"
Bird::Bird()
    : x(100),
      y(250),
      width(40),
      height(30),
      velocity(0),
      gravity(0.5f),
      jumpStrength(10.0f),
      texture (nullptr)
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
    SDL_RenderCopy(renderer,
               texture,
               nullptr,
               &birdRect);
}

SDL_Rect Bird::getRect() const
{
    SDL_Rect rect;
    rect.x = static_cast<int>(x);
    rect.y = static_cast<int>(y);
    rect.w = width;
    rect.h = height;
    return rect;
}

bool Bird::loadTexture(SDL_Renderer* renderer)
{
    SDL_Surface* surface = IMG_Load("assets/bird.png");

    if (surface == nullptr)
    {
        return false;
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_FreeSurface(surface);

    if (texture == nullptr)
    {
        return false;
    }

    return true;
}

void Bird::reset()
{
    x = 100;
    y = 250;
    velocity = 0;
}