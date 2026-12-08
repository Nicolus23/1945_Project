#ifndef SCORE_H
#define SCORE_H
#include <stdint.h>

void score_reset();
void score_add(uint32_t points);
uint32_t score_get();

#endif //SCORE_H