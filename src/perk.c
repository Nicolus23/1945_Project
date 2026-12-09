#include "perk.h"
#include "game.h"
#include "raymath.h"
#include "raylib.h"
#include "perk_manager.h"
void perk_reset(perk_t* perk)
{
    perk->position = (Vector2){GetRandomValue(0, SCREEN_WIDTH - perk->frame_rec.width), -perk->frame_rec.height};
    perk->direction = (Vector2){0.0f, 1.0f};
    perk->speed = 100.0f;
    perk->velocity = Vector2Scale(perk->direction, perk->speed);
    perk->picked = false;
    perk->is_active = true;
}

void perk_update(perk_t* perk)
{
    if (perk->picked || perk->position.y >= SCREEN_HEIGHT)
    {
        perk_manager_restore(perk);
        return;
    }
    
    perk->position = Vector2Add(perk->position, Vector2Scale(perk->velocity, GetFrameTime()));
}

void perk_update_callback(void* self)
{
    perk_update((perk_t*)self);
}

void perk_draw(perk_t* perk)
{
    DrawTextureRec(atlas_perk, perk->frame_rec, perk->position, WHITE);
}

void perk_draw_callback(void* self)
{
    perk_draw((perk_t*)self);
}

void perk_on_collide(perk_t* perk, void* other, collider_channel_t other_type)
{
    
}

void perk_on_collide_callback(void* self, void* other, collider_channel_t other_type)
{
    perk_on_collide((perk_t*)self, other, other_type);
}
