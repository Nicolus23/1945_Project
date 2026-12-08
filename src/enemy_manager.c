#include "enemy_manager.h"
#include "aiv_list.h"
#include <stdlib.h>
#include "raylib.h" 
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
aiv_list_t enemy_pools[enemy_LAST];
float next_spawn;
static enemy_t* enemy_create(enemy_type_t type)
{
    enemy_t* enemy = malloc(sizeof(enemy_t));
    enemy->type = type;
    enemy->is_active = false;
    enemy->hit = false;
    
    switch (enemy->type)
    {
        case enemy_standard:
            enemy->frame_rec = (Rectangle){4.0f, 4.0f, 32.0f, 32.0f};
            enemy->position = (Vector2){0};
            enemy->direction = (Vector2){0};
            enemy->velocity = (Vector2){0};
            enemy->speed = 50.0f;
            enemy->energy = 10.0f;
            enemy->next_shoot = 0.0f;
            enemy->collider.type = enemy_channel;
            enemy->collider.collision_mask = player_bullet_channel;
            enemy->collider.position = &enemy->position;
            enemy->collider.size = (Vector2){enemy->frame_rec.width, enemy->frame_rec.height};
            enemy->animator.atlas_base = (Vector2){70.0f, 169.0f};
            enemy->animator.atlas_offset = (Vector2){33.0f, 0.0f};
            enemy->animator.can_play = false;
            enemy->animator.currentFrame = 0;
            enemy->animator.frames_total = 6;
            enemy->animator.framesCounter = 0;
            enemy->animator.framesSpeed = 6;
            enemy->animator.on_end = enemy_on_die_callback; 
            enemy->animator.self = enemy;
            enemy->points = 50;
            break;
        case enemy_double_fire:
            enemy->frame_rec = (Rectangle){4.0f, 37.0f, 32.0f, 32.0f};
            enemy->position = (Vector2){0};
            enemy->direction = (Vector2){0};
            enemy->velocity = (Vector2){0};
            enemy->speed = 50.0f;
            enemy->energy = 10.0f;
            enemy->next_shoot = 0.0f;
            enemy->collider.type = enemy_channel;
            enemy->collider.collision_mask = player_bullet_channel;
            enemy->collider.position = &enemy->position;
            enemy->collider.size = (Vector2){enemy->frame_rec.width, enemy->frame_rec.height};
            break;
        case enemy_diagonal_double_fire:
            enemy->frame_rec = (Rectangle){4.0f, 70.0f, 32.0f, 32.0f};
            enemy->position = (Vector2){0};
            enemy->direction = (Vector2){0};
            enemy->velocity = (Vector2){0};
            enemy->speed = 50.0f;
            enemy->energy = 10.0f;
            enemy->next_shoot = 0.0f;         
            enemy->collider.type = enemy_channel;
            enemy->collider.collision_mask = player_bullet_channel;
            enemy->collider.position = &enemy->position;
            enemy->collider.size = (Vector2){enemy->frame_rec.width, enemy->frame_rec.height};   
            break;
        case enemy_zig_zag:
            enemy->frame_rec = (Rectangle){4.0f, 103.0f, 32.0f, 32.0f};
            enemy->position = (Vector2){0};
            enemy->direction = (Vector2){0};
            enemy->velocity = (Vector2){0};
            enemy->speed = 50.0f;
            enemy->energy = 10.0f;
            enemy->next_shoot = 0.0f;
            enemy->collider.type = enemy_channel;
            enemy->collider.collision_mask = player_bullet_channel;
            enemy->collider.position = &enemy->position;
            enemy->collider.size = (Vector2){enemy->frame_rec.width, enemy->frame_rec.height};
            break;
        case enemy_kamikaze:
            enemy->frame_rec = (Rectangle){4.0f, 136.0f, 32.0f, 32.0f};
            enemy->position = (Vector2){0};
            enemy->direction = (Vector2){0};
            enemy->velocity = (Vector2){0};
            enemy->speed = 50.0f;
            enemy->energy = 10.0f;
            enemy->next_shoot = 0.0f;
            enemy->collider.type = enemy_channel;
            enemy->collider.collision_mask = player_bullet_channel;
            enemy->collider.position = &enemy->position;
            enemy->collider.size = (Vector2){enemy->frame_rec.width, enemy->frame_rec.height};
            break;
        default:
            break;
    }
    return enemy;
}

void enemy_manager_init()
{
    for (size_t i = 0; i < enemy_LAST; ++i)
    {
        aiv_list_init(&enemy_pools[i]);
        for (size_t j = 0; j < ENEMY_POOLS_SIZE; ++j)
        {
            aiv_list_add(&enemy_pools[i], enemy_create((enemy_type_t)i));
        }
    }
    enemy_manager_reset();
}

enemy_t* enemy_manager_get(enemy_type_t type)
{
    int index = (int)type;
    if (aiv_list_size(&enemy_pools[index]) > 0)
    {
        enemy_t* enemy = aiv_list_pop_front(&enemy_pools[index]);
        enemy->is_active = true;
        enemy_reset(enemy);
        update_manager_add(enemy, enemy_update_callback);
        physic_manager_add(enemy, enemy->collider, enemy_on_collide_callback);
        draw_manager_add(enemy, enemy_draw_callback);
        return enemy;
    }
    return NULL;
}

void enemy_manager_update()
{
    next_spawn -= GetFrameTime();
    if (next_spawn <= 0)
    {
        next_spawn = GetRandomValue(3, 5);
        enemy_t* enemy = enemy_manager_get(enemy_standard);
    }
}

void enemy_manager_restore(enemy_t* enemy)
{
    update_manager_remove(enemy);
    physic_manager_remove(enemy);
    draw_manager_remove(enemy);
    enemy->is_active = false;
    aiv_list_add(&enemy_pools[(int)enemy->type],enemy);
}

void enemy_manager_reset()
{
    next_spawn = GetRandomValue(1, 3);
}
