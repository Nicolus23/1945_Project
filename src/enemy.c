#include "enemy.h"
#include "enemy_manager.h"
#include "bullet_manager.h"
#include "game.h"
#include "raymath.h"
#include "score.h"
#include "random.h"
#include "sound_manager.h"
static Vector2* target_position = NULL;
static Vector2 target_size; 

void enemy_reset(enemy_t* enemy)
{
    enemy->position = (Vector2){GetRandomValue(0, SCREEN_WIDTH - enemy->frame_rec.width), -enemy->frame_rec.height};
    enemy->hit = false;
    switch (enemy->type)
    {
        case enemy_standard:
        enemy->direction = (Vector2){0.0f, 1.0f};
        enemy->energy = 10;
        enemy->next_shoot = random_float_range(0.5f, 2.0f);
        break;
        
        case enemy_double_fire:
        enemy->direction = (Vector2){0.0f, 1.0f};
        enemy->energy = 10;
        enemy->next_shoot = enemy->fire_rate;
        break;
        
        case enemy_kamikaze:
        enemy->direction = (Vector2){0.0f, 1.0f};
        enemy->energy = 10;
        break;
        
        case enemy_zig_zag:
        enemy->direction = (Vector2){0.0f, 1.0f};
        enemy->energy = 10;
        enemy->next_shoot = random_float_range(0.5f, 2.0f);
        enemy->zig_zag_time = 0.0f;
        enemy->position.x = random_float_range(enemy->zig_zag_amplitude, SCREEN_WIDTH - enemy->frame_rec.width - enemy->zig_zag_amplitude);
        enemy->zig_zag_base_x = enemy->position.x;
        break;
        default:
        break;
    }
    enemy->is_diving = false;
    enemy->hurt_player = true;
    enemy->velocity = Vector2Scale(enemy->direction, enemy->speed); 
    enemy->animator.can_play = false;
    enemy->animator.currentFrame = 0;
    enemy->animator.framesCounter = 0;
    enemy->frame_rec = enemy->idle_frame;
    enemy->rotation = 0.0f;
}

static void kamikaze_update(enemy_t* enemy)
{
    if (enemy->is_diving || enemy->hit || !target_position) return;
    if (enemy->position.y <= 0.0f) return;                    
    Vector2 from = {enemy->position.x + enemy->frame_rec.width * 0.5f, enemy->position.y + enemy->frame_rec.height * 0.5f};
    Vector2 to = {target_position->x + target_size.x * 0.5f, target_position->y + target_size.y * 0.5f};
    if (to.y <= from.y) return;
    if (Vector2Distance(from, to) > enemy->trigger_distance) return;      
    enemy->direction = Vector2Normalize(Vector2Subtract(to, from));
    enemy->velocity = Vector2Scale(enemy->direction, enemy->dive_speed);
    enemy->rotation = atan2f(enemy->direction.y, enemy->direction.x) * RAD2DEG - 90.0f;
    enemy->is_diving = true; 
}
static void enemy_zig_zag_update(enemy_t* enemy)
{
    enemy->zig_zag_time += GetFrameTime();
    enemy->position.x = enemy->zig_zag_base_x + enemy->zig_zag_amplitude * sinf(enemy->zig_zag_frequency * enemy->zig_zag_time);
}
void enemy_update(enemy_t* enemy)
{
    if(enemy->type == enemy_kamikaze) kamikaze_update(enemy);
    
    enemy->position = Vector2Add(enemy->position, Vector2Scale(enemy->velocity, GetFrameTime()));
    
    if(enemy->type == enemy_zig_zag) enemy_zig_zag_update(enemy);
    
    if (enemy->position.y >= SCREEN_HEIGHT || enemy->position.x + enemy->frame_rec.width < 0 || enemy->position.x >= SCREEN_WIDTH)
    {
        enemy_manager_restore(enemy);
        return;
    }
    if (enemy->type != enemy_kamikaze)
    {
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
    // DrawTextureRec(atlas, enemy->frame_rec, enemy->position, WHITE);    
    if (enemy->type == enemy_kamikaze && enemy->is_diving && !enemy->hit)
    {
        float w = enemy->frame_rec.width;
        float h = enemy->frame_rec.height;
        Rectangle dest = { enemy->position.x + w * 0.5f,
                           enemy->position.y + h * 0.5f,
                           w, h };
        DrawTexturePro(atlas, enemy->frame_rec, dest,
                       (Vector2){ w * 0.5f, h * 0.5f }, enemy->rotation, WHITE);
    }
    else
    {
        DrawTextureRec(atlas, enemy->frame_rec, enemy->position, WHITE);
    }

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
        case enemy_zig_zag:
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
    //TraceLog(LOG_INFO, "enemy tipo %d y=%.0f colpito da canale %d", self->type, self->position.y, other_type);
    // self->animator.can_play = true;
    if(self->hit) return;
    if(self->position.y <= 0.0f) return;
    if (other_type == player_bullet_channel && ((bullet_t*)other)->hit) return;
    self->hit = true;
    if (other_type == player_bullet_channel)
    {
        self->hurt_player = false;
    }

    if (!self->animator.can_play)
    {
        animation_start(&self->animator, &self->frame_rec);
        sound_manager_play_sfx(sfx_explosion);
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
            case enemy_zig_zag:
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

void enemy_set_target(Vector2* position, Vector2 size)
{
    target_position = position;
    target_size = size;
}



