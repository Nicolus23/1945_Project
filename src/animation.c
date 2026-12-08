#include "animation.h"

static void apply_frame(animator_t* animator, Rectangle* frame_rec)
{
    frame_rec->x = animator->atlas_base.x + animator->atlas_offset.x * animator->currentFrame;
    frame_rec->y = animator->atlas_base.y + animator->atlas_offset.y * animator->currentFrame;
}

void animation_start(animator_t* animator, Rectangle* frame_rec)
{
    animator->can_play = true;
    animator->currentFrame = 0;
    animator->framesCounter = 0;
    apply_frame(animator, frame_rec);
}

void animation_play_oneshot(animator_t* animator, Rectangle* frame_rec)
{
    if (!animator->can_play) return;
    animator->framesCounter++;
    if (animator->framesCounter >= 60 / animator->framesSpeed)
    {
        animator->framesCounter = 0;
        
        animator->currentFrame = (animator->currentFrame + 1) /*% animator->frames_total*/;
        // frame_rec->x = animator->atlas_base.x + animator->atlas_offset.x * animator->currentFrame;
        // frame_rec->y = animator->atlas_base.y + animator->atlas_offset.y * animator->currentFrame;
        if (animator->currentFrame >= animator->frames_total)
        {
            animator->can_play = false;
            animator->on_end(animator->self);
            return;
        } 
        apply_frame(animator, frame_rec);
    }
}