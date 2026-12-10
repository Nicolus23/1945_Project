#ifndef PLAYER
#define PLAYER
#include "raylib.h"
#include "stdint.h"
#include "collider_config.h"
#include "perk.h"
#include "animation.h"
#define MAX_PLAYER_BULLETS 100

typedef struct player
{
    animator_t animator;
    collider_t collider;
    Rectangle frame_rec; 
    Rectangle explosion_rec;
    Vector2 position;
    Vector2 direction;
    Vector2 velocity;
    float max_energy;
    float energy;
    float speed;
    float player_sheet_vertical_offset;
    float invincibility_duration;
    float invincibility_counter;
    float speed_boost_timer;
    float speed_boost_duration;
    float vshape_firing_boost_timer;
    float vshape_firing_boost_duration;
    int8_t life_max;
    int8_t life_count;
    int8_t current_frame;
    int8_t frames_counter;
    int8_t frames_speed; //How many frames i want to show in a second   
    bool is_invincible;
    bool is_dead;
    bool is_speed_boost;
    bool is_vshape_firing_boost;
    bool death_handled;
} player_t;

void player_init(player_t* player);
void update_animation(player_t* player);     
void player_input(player_t* player);
void player_move(player_t* player);
void player_update(player_t* player);
void player_update_callback(void* self);
void check_bounds(player_t* player);
void player_on_collide(player_t* player, void* other, collider_channel_t other_type);
void player_on_collide_callback(void* self, void* other, collider_channel_t other_type);
void shoot(player_t* player);
void player_draw(player_t* player);
void player_draw_callback(void* self);
void player_take_dmg(player_t* player, float amount);
void player_check_invincibility(player_t* player);
void player_apply_perk(player_t* player, perk_type_t type);
void player_check_speed_boost(player_t* player);
void player_check_vshape_firing_boost(player_t* player);
void player_on_explosion_end_callback(void* self);

#endif //PLAYER