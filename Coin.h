#ifndef COIN_H
#define COIN_H

#include "PowerUp.h"

class Coin : public PowerUp
{
private:
    float x;
    float y;

    int size;
    float speed;

public:
    Coin(float startX, float startY);

    void update() override;
    void render(SDL_Renderer* renderer) override;

    bool isOffScreen() const override;
    bool collidesWith(const SDL_Rect& birdRect) const override;

    float getX() const override;
    void collect(Game& game) override;
};

#endif