#ifndef POWERUP_H
#define POWERUP_H

#include <SDL2/SDL.h>
class Game;
class PowerUp
{
public:
    virtual ~PowerUp() = default;

    virtual void update() = 0;
    virtual void render(SDL_Renderer* renderer) = 0;

    virtual bool isOffScreen() const = 0;
    virtual bool collidesWith(const SDL_Rect& birdRect) const = 0;
    virtual void collect(Game& game) = 0;
    virtual float getX() const = 0;
};

#endif