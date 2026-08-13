#ifndef EXTRA_LIFE_H
#define EXTRA_LIFE_H

#include "PowerUp.h"

class ExtraLife : public PowerUp
{
private:
    float x;
    float y;

    int width;
    int height;

    float speed;

public:
    ExtraLife(float startX, float startY);
    float getX() const override;
    void update() override;
    void render(SDL_Renderer* renderer) override;
    void collect(Game& game) override;
    bool isOffScreen() const override;
    bool collidesWith(const SDL_Rect& birdRect) const override;
};

#endif