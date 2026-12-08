#include "bullet.h"
#include "raylib.h"
#include "raymath.h"
#include "game.h"
#include "bullet_manager.h"

void bullet_shoot(bullet_t* bullet, Vector2 shoot_position, Vector2 shoot_direction)
{
    bullet->position = shoot_position;
    bullet->velocity = Vector2Scale(Vector2Normalize(shoot_direction), bullet->speed);
    
}
void bullet_update(bullet_t* bullet)
{
    Vector2 v = Vector2Scale(bullet->velocity, GetFrameTime()); 
    bullet->position = Vector2Add(bullet->position, v);
    if (bullet->hit || bullet->position.y < -bullet->frame_rec.height || bullet->position.y >= SCREEN_HEIGHT || bullet->position.x < -bullet->frame_rec.width || bullet->position.x >= SCREEN_WIDTH)
    {
        bullet_manager_restore(bullet);
        return;
    }
    
}
void bullet_update_callback(void* self)
{
    bullet_update((bullet_t*)self);
}
void bullet_on_collide(bullet_t* self, void *other, collider_channel_t other_type)
{
    self->hit = true;
}
void bullet_on_collide_callback(void* self, void* other, collider_channel_t other_type)
{
    bullet_on_collide((bullet_t*)self, other, other_type);
}
void bullet_draw(bullet_t *bullet)
{
    DrawTextureRec(atlas, bullet->frame_rec, bullet->position, WHITE);
}

void bullet_draw_callback(void *self)
{
    bullet_draw((bullet_t*)self);
}
