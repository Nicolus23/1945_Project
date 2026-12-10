#ifndef BULLET
#define BULLET
#include "raylib.h"
#include "collider_config.h"

typedef enum bullet_type
{
    bullet_standard, bullet_double, bullet_enemy, bullet_enemy_double, bullet_LAST
}bullet_type_t;

typedef struct bullet
{
    collider_t collider;
    Rectangle frame_rec;
    Vector2 position;
    Vector2 velocity;
    bullet_type_t type;
    int damage;
    float speed;
    float rotation;
    float sprite_facing;
    bool is_active;
    bool hit;
} bullet_t;

void bullet_shoot(bullet_t* bullet, Vector2 shoot_position, Vector2 shoot_direction);
void bullet_update(bullet_t* bullet);
void bullet_update_callback(void* self);
void bullet_on_collide(bullet_t* self, void* other, collider_channel_t other_type);
void bullet_on_collide_callback(void* self, void* other, collider_channel_t other_type);
void bullet_draw(bullet_t* bullet);
void bullet_draw_callback(void* self);
#endif //BULLET