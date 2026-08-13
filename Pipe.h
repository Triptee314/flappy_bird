#ifndef PIPE_H
#define PIPE_H
#include "Obstacle.h"

#include <SDL2/SDL.h>

class Pipe : public Obstacle
{
private:
    float x;

  
    int width;

    int gapCenterY;

    int gapHeight;
    bool passed;
    float speed;

public:
    Pipe(float startX);

    void update() override;
    void render(SDL_Renderer* renderer) override;

    bool isOffScreen() const override;

    float getX() const override;
    int getWidth() const override;

    bool hasPassed() const override;
    void setPassed() override;

    void reset(float newX) override;

    bool collidesWith(const SDL_Rect& birdRect) override;

    SDL_Rect getTopRect() const;
    SDL_Rect getBottomRect() const;

    int getGapCenterY() const;
    void setGapCenterY(int y);

};



#endif