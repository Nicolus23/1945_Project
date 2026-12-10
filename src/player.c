#include "player.h"
#include "game.h"
#include <stdlib.h>
#include "bullet_manager.h"
#include "raymath.h"
#include "game.h"
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
#include "enemy.h"
#include "sound_manager.h"


#define BLINK_INTERVAL 0.1f

void player_init(player_t* player)
{
    player->frame_rec = (Rectangle){303.0f, 104.0f, 63.0f, 63.0f};
    player->position = (Vector2){SCREEN_CENTER_WIDTH - (player->frame_rec.width * 0.5f), SCREEN_HEIGHT * 0.7f};
    player->direction = (Vector2){0};
    player->velocity = (Vector2){0};
    player->max_energy = 100.0f;
    player->energy = player->max_energy;
    player->speed = 300.0f;
    player->player_sheet_vertical_offset = 66.0f;
    player->life_max = 3;
    player->life_count = player->life_max;
    player->current_frame = 0;
    player->frames_counter = 0;
    player->frames_speed = 3;
    player->collider.type = player_channel;
    player->collider.collision_mask = enemy_bullet_channel | perk_channel | enemy_channel;
    player->collider.position = &player->position;
    player->collider.size = (Vector2){player->frame_rec.width, player->frame_rec.height};
    player->is_invincible = false;
    player->invincibility_duration = 3.0f;
    player->invincibility_counter = player->invincibility_duration;
    player->is_dead = false;
    player->is_speed_boost = false;
    player->is_vshape_firing_boost = false;
    player->speed_boost_timer = 0.0f;
    player->speed_boost_duration = 10.0f;
    player->vshape_firing_boost_timer = 0.0f;
    player->vshape_firing_boost_duration = 5.0f;
    player->explosion_rec = (Rectangle){4.0f, 301.0f, 64.0f, 64.0f};
    player->animator.atlas_base = (Vector2){player->explosion_rec.x, player->explosion_rec.y};
    player->animator.atlas_offset = (Vector2){66.0f, 0.0f};
    player->animator.frames_total = 7;
    player->animator.framesSpeed = 7;
    player->animator.currentFrame = 0;
    player->animator.framesCounter = 0;
    player->animator.can_play = false;
    player->animator.on_end = player_on_explosion_end_callback;
    player->animator.self = player;
    player->death_handled = false;
    update_manager_add(player, player_update_callback);
    physic_manager_add(player, player->collider, player_on_collide_callback);
    draw_manager_add(player, player_draw_callback);
}

void update_animation(player_t* player)
{
    player->frames_counter++;
    if (player->frames_counter >= 60 / player->frames_speed)
    {
        player->frames_counter = 0;
        player->current_frame = (player->current_frame + 1) % 3;
        player->frame_rec.y = 104.0f + player->player_sheet_vertical_offset * player->current_frame;
    }
}
void player_update(player_t* player)
{
    if (player->is_dead) 
    {
        if (!player->death_handled)
        {
            physic_manager_remove(player);
            player->death_handled = true;
        }
        animation_play_oneshot(&player->animator, &player->explosion_rec);
        return;
    }
    
    update_animation(player);
    player_input(player);
    player_move(player);
    check_bounds(player);
    player_check_invincibility(player);
    player_check_speed_boost(player);
    player_check_vshape_firing_boost(player);
}

void player_update_callback(void* self)
{
    player_update((player_t*)self);
}
void player_input(player_t* player)
{
    if (IsKeyDown(KEY_UP))
        player->direction.y = -1;
    else if (IsKeyDown(KEY_DOWN))
        player->direction.y = 1;
    else
        player->direction.y = 0;

    if (IsKeyDown(KEY_LEFT))
        player->direction.x = -1;
    else if (IsKeyDown(KEY_RIGHT))
        player->direction.x = 1;
    else
        player->direction.x = 0;
    
    if (IsKeyPressed(KEY_SPACE))
    {
        shoot(player);
    }
}

void player_move(player_t* player)
{
    if (Vector2Length(player->direction) > 1)
    {
        player->direction = Vector2Normalize(player->direction);
    }
    player->velocity = Vector2Scale(player->direction, player->speed);  
    player->position = Vector2Add(player->position, Vector2Scale(player->velocity, GetFrameTime()));
}

void check_bounds(player_t* player)
{
    if (player->position.x < 0.0f)
    {
        player->position.x = 0.0f;
    }
    else if (player->position.x + player->frame_rec.width >= SCREEN_WIDTH)
    {
        player->position.x = SCREEN_WIDTH - player->frame_rec.width;
    }
    if (player->position.y < 0.0f)
    {
        player->position.y = 0.0f;
    }
    else if (player->position.y + player->frame_rec.height >= SCREEN_HEIGHT - 80)
    {
        player->position.y = SCREEN_HEIGHT - 80 - player->frame_rec.height;
    }
}

void player_on_collide(player_t* player, void* other, collider_channel_t other_type)
{
    
    switch (other_type)
    {
        case enemy_bullet_channel:
            if(player->is_invincible || player->is_dead) return;
            bullet_t* bullet = (bullet_t*)other;
            if(bullet->hit) return;
            player_take_dmg(player, bullet->damage);
            break;
        case perk_channel:
            if(player->is_dead) return;
            perk_t* perk = (perk_t*)other;
            if(perk->picked) return;
            perk->picked = true;
            player_apply_perk(player, perk->type);
            sound_manager_play_sfx(sfx_perk);
            break;
        case enemy_channel:
            if(player->is_invincible || player->is_dead) return;
            enemy_t* enemy = (enemy_t*)other;
            if(!enemy->hurt_player || enemy->position.y <= 0.0f) return;
            enemy->hurt_player = false;
            player_take_dmg(player, enemy->contact_damage);
            break;
        default:
            break;
    }
}

void player_on_collide_callback(void* self, void* other, collider_channel_t other_type)
{
    player_on_collide((player_t*)self, other, other_type);    
}

void shoot(player_t* player)
{
    bullet_t* bullet;
    if (player->is_vshape_firing_boost)
    {
        Vector2 dir = {-1.0f, -1.0f};
        dir = Vector2Normalize(dir);
        bullet = bullet_manager_get(bullet_standard);
        if (bullet)
        {
            bullet_shoot(bullet, (Vector2){player->position.x + (player->frame_rec.width * 0.28f), player->position.y - 15}, dir);
        }
        bullet = bullet_manager_get(bullet_standard);
        dir = (Vector2){1.0f, -1.0f};
        dir = Vector2Normalize(dir);
        if (bullet)
        {
            bullet_shoot(bullet, (Vector2){player->position.x + (player->frame_rec.width * 0.28f), player->position.y - 15}, dir);
        }
    }
    
    bullet = bullet_manager_get(bullet_standard);
    if (bullet)
    {
        bullet_shoot(bullet, (Vector2){player->position.x + (player->frame_rec.width * 0.28f), player->position.y - 15}, (Vector2){0.0f, -1.0f});
    }
    sound_manager_play_sfx(sfx_shoot);
}

void player_draw(player_t* player)
{
    if(player->is_dead) 
    {
        if (player->animator.can_play)    
        {
            Vector2 pos = { player->position.x + player->frame_rec.width * 0.5f - player->explosion_rec.width * 0.5f, player->position.y + player->frame_rec.height * 0.5f - player->explosion_rec.height * 0.5f};
            DrawTextureRec(atlas, player->explosion_rec, pos, WHITE);
        }
        return;
    }
    
    if (player->is_invincible)
    {
        int phase = (int)(player->invincibility_counter / BLINK_INTERVAL);
        if ((phase % 2) == 0) return;
    }
    
    DrawTextureRec(atlas, player->frame_rec, player->position, WHITE);
}

void player_draw_callback(void *self)
{
    player_draw((player_t*)self);
}

void player_take_dmg(player_t* player, float amount)
{   
    // if(player->is_dead) return;
    sound_manager_play_sfx(sfx_player_hit);
    player->energy -= amount;
    if (player->energy > 0) return;
    player->life_count--;

    // player->energy = 0.0f;
    if (player->life_count <= 0)
    {
        // Death
        player->life_count = 0;
        player->is_dead = true;
        animation_start(&player->animator, &player->explosion_rec);
        sound_manager_play_sfx(sfx_explosion);
        
    }
    else
    {
        player->energy = player->max_energy;
        player->is_invincible = true;
    }
}

void player_check_invincibility(player_t* player)
{
    if (!player->is_invincible) return;
    player->invincibility_counter -= GetFrameTime();
    if (player->invincibility_counter <= 0.0f)
    {
        player->is_invincible = false;
        player->invincibility_counter = player->invincibility_duration;
    }
}


void player_apply_perk(player_t* player, perk_type_t type)
{
    switch (type)
    {
        case perk_life_bonus:
            if (player->life_count < player->life_max) player->life_count++;
            break;
        case perk_speed:
            if (!player->is_speed_boost)              
            {
                player->is_speed_boost = true;
                player->speed += 200.0f;
            }
            player->speed_boost_timer = 0.0f;         
            break;
        case perk_vshape_firing:
            player->is_vshape_firing_boost = true;
            player->vshape_firing_boost_timer = 0.0f;
            break;
        default:
            break;
    }
}

void player_check_speed_boost(player_t* player)
{
    if (!player->is_speed_boost) return;
    player->speed_boost_timer += GetFrameTime();
    if (player->speed_boost_timer >= player->speed_boost_duration)
    {
        player->is_speed_boost = false;
        player->speed -= 200.0f;
        player->speed_boost_timer = 0.0f;
    }
}

void player_check_vshape_firing_boost(player_t* player)
{
    if(!player->is_vshape_firing_boost) return;
    player->vshape_firing_boost_timer += GetFrameTime();
    if (player->vshape_firing_boost_timer >= player->vshape_firing_boost_duration)
    {
        player->is_vshape_firing_boost = false;
        player->vshape_firing_boost_timer = 0.0f;
    }
}
void player_on_explosion_end_callback(void* self)
{
    
}