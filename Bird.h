#ifndef BIRD_H
#define BIRD_H

#include <SDL2/SDL.h>

class Bird
{
private:
    float x;
    float y;

    int width;
    int height;

    float velocity;
    float gravity;
    float jumpStrength;

public:
    Bird();

    void jump();

    void update();

    void render(SDL_Renderer* renderer);
};

#endif