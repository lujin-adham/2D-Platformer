#ifndef SCORE_H
#define SCORE_H

class Score
{
private:
    int points;

public:
    Score();

    void addPoints(int value);
    int getScore() const;
    void reset();
};

#endif
