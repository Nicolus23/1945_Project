#ifndef PLAYER
#define PLAYER
#include "raylib.h"
#include "stdint.h"
#include "collider_config.h"
#define MAX_PLAYER_BULLETS 100

typedef struct player
{
    collider_t collider;
    Rectangle frame_rec; 
    Vector2 position;
    Vector2 direction;
    Vector2 velocity;
    float energy;
    float speed;
    float player_sheet_vertical_offset;
    int8_t life_max;
    int8_t life_count;
    int8_t current_frame;
    int8_t frames_counter;
    int8_t frames_speed; //How many frames i want to show in a second   
} player_t;

void player_init(player_t* player);
void update_animation(player_t* player);     
void player_input(player_t* player);
void player_move(player_t* player);
void player_update(player_t* player);
void player_update_callback(void* self);
void check_bounds(player_t* player);
void player_on_collide(void *self, void *other, collider_channel_t other_type);
void shoot(player_t* player);
void player_draw(player_t* player);
void player_draw_callback(void* self);


#endif //PLAYER