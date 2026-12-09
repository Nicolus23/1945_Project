#ifndef PERK_H
#define PERK_H
#include "collider_config.h"
#include <stdbool.h>
typedef enum perk_type
{
    perk_life_bonus, perk_speed, perk_vshape_firing , perk_LAST
}perk_type_t;

typedef struct perk
{
    collider_t collider;
    Rectangle frame_rec;
    Vector2 position;
    Vector2 direction;
    Vector2 velocity;
    perk_type_t type;
    float speed;
    bool picked;
    bool is_active;
}perk_t;

void perk_reset(perk_t* perk);
void perk_update(perk_t* perk);
void perk_update_callback(void* self);
void perk_draw(perk_t* perk);
void perk_draw_callback(void* self);
void perk_on_collide(perk_t* perk, void* other, collider_channel_t other_type);
void perk_on_collide_callback(void* self, void* other, collider_channel_t other_type);


#endif //PERK_H