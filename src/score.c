#include "score.h"

static uint32_t score;

void score_reset()
{
    score = 0;
}

void score_add(uint32_t points)
{
    score += points;
}

uint32_t score_get()
{
    return score;
}
