#include "MovingPipe.h"

MovingPipe::MovingPipe(float startX)
    : Pipe(startX), verticalSpeed(2.0f)
{
}

void MovingPipe::update()
{
    Pipe::update();

    int newY = getGapCenterY() + verticalSpeed;

    if (newY <= 150 || newY >= 450)
    {
        verticalSpeed = -verticalSpeed;
    }

    setGapCenterY(newY);
}