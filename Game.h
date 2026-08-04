#ifndef GAME_H
#define GAME_H
#include "Bird.h"
#include <SDL2/SDL.h>
#include <vector>
#include "Pipe.h"

class Game
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    // void clean();
    bool running;
    Bird bird;
    std::vector<Pipe> pipes;

public:
    Game();
    ~Game();

    bool init();
    void run();
    
};

#endif