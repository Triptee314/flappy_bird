#ifndef MOVINGPIPE_H
#define MOVINGPIPE_H

#include "Pipe.h"

class MovingPipe : public Pipe
{
private:
    float verticalSpeed;

public:
    MovingPipe(float startX);

    void update() override;
};

#endif