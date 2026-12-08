#ifndef ANIMATION_H
#define ANIMATION_H
#include <stdint.h>
#include "raylib.h"

typedef void(*on_end_animation_function)(void* self);



typedef struct animator
{
    void* self;
    Vector2 atlas_base;
    Vector2 atlas_offset;
    on_end_animation_function on_end;
    uint8_t framesCounter;
    uint8_t framesSpeed;
    uint8_t currentFrame;
    uint8_t frames_total;
    bool    can_play;
} animator_t;

void animation_start(animator_t* animator, Rectangle* frame_rec);
void animation_play_oneshot(animator_t* animator, Rectangle* frame_rec);

#endif //ANIMATION_H