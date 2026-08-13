#ifndef GAME_H
#define GAME_H
#include "Bird.h"
#include <SDL2/SDL.h>
#include <vector>
#include "Pipe.h"
#include <SDL2/SDL_ttf.h>
#include "Obstacle.h"
#include "Coin.h"

class Game
{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    // void clean();
    bool running;
    bool gameOver;
    Bird bird;
    std::vector<Obstacle*> obstacles;
    std::vector<PowerUp*> powerUps;
    int score;
    int coinTimer;
    int lives;
    int invincibleTimer;
    TTF_Font* font;

public:
    Game();
    ~Game();

    bool init();
    void run();
    void restart();
    void addScore();
    void addLife();
    
};

#endif