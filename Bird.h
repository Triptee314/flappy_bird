#ifndef BIRD_H
#define BIRD_H
#include <SDL2/SDL_image.h>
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
    SDL_Texture* texture;

public:
    Bird();

    void jump();

    void update();

    void render(SDL_Renderer* renderer);
    SDL_Rect getRect() const;

    bool loadTexture(SDL_Renderer* renderer);
    void destroyTexture();
    void reset();
};

#endif