#include "enemy.h"
#include "enemy_manager.h"
#include "bullet_manager.h"
#include "game.h"
#include "raymath.h"
#include "score.h"
#include "random.h"

void enemy_reset(enemy_t* enemy)
{
    enemy->position = (Vector2){GetRandomValue(0, SCREEN_WIDTH - enemy->frame_rec.width), -enemy->frame_rec.height};
    enemy->hit = false;

    switch (enemy->type)
    {
        case enemy_standard:
            enemy->energy = 10;
            enemy->next_shoot = random_float_range(1.0f , 2.5f);
            break;
        
        case enemy_double_fire:
            enemy->energy = 10;
            enemy->next_shoot = enemy->fire_rate;
            break;
        default:
            break;
    }

}

void enemy_update(enemy_t* enemy)
{
    switch (enemy->type)
    {
        case enemy_standard:
            enemy->direction = (Vector2){0.0f, 1.0f};
            enemy->velocity = Vector2Scale(enemy->direction, enemy->speed);    
            enemy->position = Vector2Add(enemy->position, Vector2Scale(enemy->velocity, GetFrameTime()));
            break;
        case enemy_double_fire:
            enemy->direction = (Vector2){0.0f, 1.0f};
            enemy->velocity = Vector2Scale(enemy->direction, enemy->speed);    
            enemy->position = Vector2Add(enemy->position, Vector2Scale(enemy->velocity, GetFrameTime()));
            break;
        default:
            break;
    }
    if (enemy->position.y >= SCREEN_HEIGHT)
    {
        enemy_manager_restore(enemy);
    }
    else
    {
        // enemy->next_shoot -= GetFrameTime();
        // if (enemy->next_shoot <= 0 && !enemy->hit)
        // {
        //     enemy->next_shoot = GetRandomValue(1, 2);
        //     enemy_shoot(enemy);
        // }   
        enemy_check_shoot(enemy);
    }
    animation_play_oneshot(&enemy->animator, &enemy->frame_rec);
}

void enemy_update_callback(void* self)
{
    enemy_update((enemy_t*)self);
}

void enemy_draw(enemy_t* enemy)
{
    DrawTextureRec(atlas, enemy->frame_rec, enemy->position, WHITE);    
}

void enemy_draw_callback(void* self)
{
    enemy_draw((enemy_t*)self);
}

void enemy_shoot(enemy_t* enemy)
{
    bullet_t* bullet;
    switch (enemy->type)
    {
        case enemy_standard:
            bullet = bullet_manager_get(bullet_enemy);
            if (bullet)
            {
                bullet_shoot(bullet, (Vector2){enemy->position.x, enemy->position.y + enemy->frame_rec.height}, (Vector2){0.0f, 1.0f});               
            }
            break;
        case enemy_double_fire:
            bullet = bullet_manager_get(bullet_enemy_double);
            if (bullet)
            {
                bullet_shoot(bullet, (Vector2){enemy->position.x, enemy->position.y + enemy->frame_rec.height}, (Vector2){0.0f, 1.0f});               
            }
            break;
        default:
            break;
    }
}

void enemy_on_collide(enemy_t* self, void* other, collider_channel_t other_type)
{
    // self->animator.can_play = true;
    self->hit = true;
    if (!self->animator.can_play)
    {
        animation_start(&self->animator, &self->frame_rec);
    }
    
}

void enemy_on_collide_callback(void* self, void* other, collider_channel_t other_type)
{
    enemy_on_collide((enemy_t*)self, other, other_type);
}

void enemy_on_die(enemy_t* enemy)
{
    score_add(enemy->points);
    enemy_manager_restore(enemy);
}

void enemy_on_die_callback(void* self)
{
    enemy_on_die((enemy_t*)self);
}

void enemy_check_shoot(enemy_t* enemy)
{
    enemy->next_shoot -= GetFrameTime();
    if (enemy->next_shoot <= 0 && !enemy->hit)
    {
        switch (enemy->type)
        {
            case enemy_standard:
                enemy->next_shoot = random_float_range(1.0f, 2.5f);
                break;
            case enemy_double_fire:
                enemy->next_shoot = enemy->fire_rate;
                break;
            default:
                break;
        }
        enemy_shoot(enemy);
    }   
}
