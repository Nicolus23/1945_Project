#include "player.h"
#include "game.h"
#include <stdlib.h>
#include "bullet_manager.h"
#include "raymath.h"
#include "game.h"
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"

void player_init(player_t* player)
{
    player->frame_rec = (Rectangle){303.0f, 104.0f, 63.0f, 63.0f};
    player->position = (Vector2){SCREEN_CENTER_WIDTH - (player->frame_rec.width * 0.5f), SCREEN_HEIGHT * 0.7f};
    player->direction = (Vector2){0};
    player->velocity = (Vector2){0};
    player->energy = 100.0f;
    player->speed = 300.0f;
    player->player_sheet_vertical_offset = 66.0f;
    player->life_max = 3;
    player->life_count = player->life_max;
    player->current_frame = 0;
    player->frames_counter = 0;
    player->frames_speed = 3;
    player->collider.type = player_channel;
    player->collider.collision_mask = enemy_bullet_channel;
    player->collider.position = &player->position;
    player->collider.size = (Vector2){player->frame_rec.width, player->frame_rec.height};
    update_manager_add(player, player_update_callback);
    physic_manager_add(player, player->collider, player_on_collide);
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
    update_animation(player);
    player_input(player);
    player_move(player);
    check_bounds(player);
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

void player_on_collide(void* self, void* other, collider_channel_t other_type)
{

}

void shoot(player_t* player)
{
    bullet_t* bullet = bullet_manager_get(bullet_standard);
    if (bullet)
    {
        bullet_shoot(bullet, (Vector2){player->position.x + (player->frame_rec.width * 0.28f), player->position.y - 15}, (Vector2){0.0f, -1.0f});
    }
}

void player_draw(player_t* player)
{
    DrawTextureRec(atlas, player->frame_rec, player->position, WHITE);
}

void player_draw_callback(void *self)
{
    player_draw((player_t*)self);
}


