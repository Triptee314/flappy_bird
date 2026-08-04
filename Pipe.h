#ifndef PIPE_H
#define PIPE_H

#include <SDL2/SDL.h>

class Pipe
{
private:
    float x;

    int screenWidth;

    int width;

    int gapCenterY;

    int gapHeight;

    float speed;

public:
    Pipe(int screenWidth);

    void update();

    void render(SDL_Renderer* renderer);

    void reset();
    bool isOffScreen();
};



#endif