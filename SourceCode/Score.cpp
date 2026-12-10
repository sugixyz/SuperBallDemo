#include "Score.h"

Score::Score()
    :score_(0)
{
}

Score::~Score()
{
}

void Score::AddScore(int amount)
{
    score_ += amount;
}

int Score::GetScore()
{
    return score_;
}
