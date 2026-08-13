#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <SDL2/SDL.h>

class Obstacle
{
public:
    virtual ~Obstacle() = default;

    virtual void update() = 0;
    virtual void render(SDL_Renderer* renderer) = 0;

    virtual bool isOffScreen() const = 0;

    virtual float getX() const = 0;
    virtual int getWidth() const = 0;

    virtual bool hasPassed() const = 0;
    virtual void setPassed() = 0;

    virtual void reset(float newX) = 0;

    virtual bool collidesWith(const SDL_Rect& birdRect) = 0;
};

#endif