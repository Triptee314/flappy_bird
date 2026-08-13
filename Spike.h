#ifndef SPIKE_H
#define SPIKE_H

#include "Obstacle.h"

class Spike : public Obstacle
{
private:
    float x;
    float y;

    int width;
    int height;

    float speed;
    bool passed;

public:
    Spike(float startX, float startY);

    void update() override;
    void render(SDL_Renderer* renderer) override;

    bool isOffScreen() const override;
    bool collidesWith(const SDL_Rect& birdRect) override;

    float getX() const override;
    int getWidth() const override;

    bool hasPassed() const override;
    void setPassed() override;

    void reset(float newX) override;
};

#endif