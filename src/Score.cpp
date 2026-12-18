
#include "Score.h"

Score::Score()
{
    points = 0;
}

void Score::addPoints(int value)
{
    if (value > 0)
    {
        points += value;
    }
}

int Score::getScore() const
{
    return points;
}

void Score::reset()
{
    points = 0;
}
