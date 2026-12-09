#ifndef COLLISION_CONFIG
#define COLLISION_CONFIG
#include "raylib.h"
#include <stdint.h>
#include <stdbool.h>
typedef enum collider_channel
{
    player_channel = 1, player_bullet_channel = 2, enemy_channel = 4, enemy_bullet_channel = 8, perk_channel = 16
}collider_channel_t;

typedef struct collider
{
    collider_channel_t type;
    uint8_t collision_mask;
    Vector2* position;
    Vector2 size;

}collider_t;

typedef void (*collide_function)(void* self, void* other, collider_channel_t other_type);

typedef struct collidable
{
    void* self;
    collider_t collider;
    collide_function on_collide;
}collidable_t;

#endif //COLLISION_CONFIG