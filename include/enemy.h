#ifndef ENEMY
#define ENEMY
#include "raylib.h"
#include <stdbool.h>
#include "collider_config.h"
#include "animation.h"

typedef enum enemy_type
{
    enemy_standard, enemy_double_fire, enemy_kamikaze, enemy_zig_zag, enemy_LAST
}enemy_type_t;

typedef struct enemy
{
    animator_t animator;
    collider_t collider;
    Rectangle frame_rec;
    Rectangle idle_frame;
    Vector2 position;
    Vector2 direction;
    Vector2 velocity;
    enemy_type_t type;
    uint32_t points;
    float trigger_distance;
    float dive_speed;
    float contact_damage;
    float speed;
    float energy;
    float next_shoot;
    float fire_rate;
    float rotation;
    float zig_zag_amplitude;
    float zig_zag_frequency;
    float zig_zag_time;
    float zig_zag_base_x;
    bool is_active;
    bool hit;
    bool is_diving;
    bool hurt_player;
} enemy_t;

void enemy_reset(enemy_t* enemy);
void enemy_update(enemy_t* enemy);
void enemy_update_callback(void* self);
void enemy_draw(enemy_t* enemy);
void enemy_draw_callback(void* self);
void enemy_shoot(enemy_t* enemy);
void enemy_on_collide(enemy_t* self, void* other, collider_channel_t other_type);
void enemy_on_collide_callback(void* self, void* other, collider_channel_t other_type);
void enemy_on_die_(enemy_t* self);
void enemy_on_die_callback(void* self);
void enemy_check_shoot(enemy_t* enemy);
void enemy_set_target(Vector2* position, Vector2 size);
#endif //ENEMY