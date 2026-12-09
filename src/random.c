#include "random.h"
#include <stdlib.h>
#include <time.h>

void random_init()
{
    srand((unsigned int)time(NULL));
}

float random_float_range(float min, float max)
{
    return min + ((float)rand() / (float)RAND_MAX) * (max - min);
}