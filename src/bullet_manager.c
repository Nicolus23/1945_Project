#include "bullet_manager.h"
#include "aiv_list.h"
#include "raymath.h"
#include <stdlib.h>
#include "bullet.h"
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
aiv_list_t bullet_pools[bullet_LAST];
static bullet_t* all_bullets[bullet_LAST * POOL_SIZE];
static size_t all_bullets_count = 0;
static bullet_t* bullet_create(bullet_type_t type)
{
    bullet_t* bullet = malloc(sizeof(bullet_t));
    bullet->type = type;
    bullet->is_active = false;
    bullet->hit = false;
    
    switch (bullet->type)
    {
        case bullet_standard:
            bullet->frame_rec = (Rectangle){39.0f, 170.0f, 28.0f, 29.0f};
            bullet->position = (Vector2){0};
            bullet->velocity = (Vector2){0};
            bullet->damage = 1;
            bullet->speed = 500.0f;
            bullet->collider.type = player_bullet_channel;
            bullet->collider.collision_mask = enemy_channel | enemy_bullet_channel;
            bullet->sprite_facing = -90.0f;
            break;
        case bullet_double:
            bullet->frame_rec = (Rectangle){5.0f, 170.0f, 29.0f, 29.0f};
            bullet->position = (Vector2){0};
            bullet->velocity = (Vector2){0};
            bullet->damage = 2;
            bullet->speed = 500.0f;
            bullet->collider.type = player_bullet_channel;
            bullet->collider.collision_mask = enemy_channel | enemy_bullet_channel;
            bullet->sprite_facing = -90.0f;
            break;
        case bullet_enemy:
            bullet->frame_rec = (Rectangle){70.0f, 202.0f, 32.0f, 32.0f};
            bullet->position = (Vector2){0};
            bullet->velocity = (Vector2){0};
            bullet->damage = 20;
            bullet->speed = 500.0f;
            bullet->collider.type = enemy_bullet_channel;
            bullet->collider.collision_mask = player_channel | player_bullet_channel;
            bullet->sprite_facing = 90.0f;
            break;
        case bullet_enemy_double:
            bullet->frame_rec = (Rectangle){5.0f, 170.0f, 29.0f, 29.0f};
            bullet->position = (Vector2){0};
            bullet->velocity = (Vector2){0};
            bullet->damage = 30;
            bullet->speed = 500.0f;
            bullet->collider.type = enemy_bullet_channel;
            bullet->collider.collision_mask = player_channel | player_bullet_channel;
            bullet->sprite_facing = 90.0f;
            break;
        default:
            break;
    }
    bullet->collider.position = &bullet->position;
    bullet->collider.size = (Vector2){bullet->frame_rec.width, bullet->frame_rec.height};
    all_bullets[all_bullets_count++] = bullet;
    return bullet;
}

void bullet_manager_init()
{
    for (size_t i = 0; i < bullet_LAST; ++i)
    {
        aiv_list_init(&(bullet_pools[i]));
        for (size_t j = 0; j < POOL_SIZE; ++j)
        {
            aiv_list_add(&bullet_pools[i], bullet_create((bullet_type_t)i));
        }
    }
}

bullet_t* bullet_manager_get(bullet_type_t type)
{
    int index = (int)type;
    if (aiv_list_size(&bullet_pools[index])> 0)
    {
        bullet_t* bullet = (bullet_t*)aiv_list_pop_front(&bullet_pools[index]);
        bullet->is_active = true;
        bullet->hit = false;
        update_manager_add(bullet, bullet_update_callback);
        physic_manager_add(bullet, bullet->collider, bullet_on_collide_callback);
        draw_manager_add(bullet, bullet_draw_callback);
        return bullet;
    }
    return NULL;
}

void bullet_manager_restore(bullet_t* bullet)
{
    if (!bullet->is_active) return;
    bullet->is_active = false;
    update_manager_remove(bullet);
    physic_manager_remove(bullet);
    draw_manager_remove(bullet);
    aiv_list_add(&bullet_pools[bullet->type], bullet); 
}

void bullet_manager_destroy()
{
    for (size_t i = 0; i < all_bullets_count; ++i)
        free(all_bullets[i]);              
    all_bullets_count = 0;

    for (size_t i = 0; i < bullet_LAST; ++i)
        aiv_list_destroy(&bullet_pools[i]);   
}
