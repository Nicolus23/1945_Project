#include "perk_manager.h"
#include "aiv_list.h"
#include <stdlib.h>
#include "graphics.h"
#include "random.h" 
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
aiv_list_t perk_pools[perk_LAST];
float next_spawn_perks;
static perk_t* all_perks[perk_LAST * PERK_POOL_SIZE];
static size_t all_perks_count = 0;
static perk_t* create_perk(perk_type_t type)
{
    perk_t* perk = (perk_t*)malloc(sizeof(perk_t));
    perk->type = type;
    perk->direction = (Vector2){0};
    perk->speed = 0.0f;
    perk->velocity = (Vector2){0};
    perk->position = (Vector2){0};
    perk->collider.type = perk_channel;
    perk->collider.collision_mask = player_channel;
    perk->collider.position = &perk->position;
    perk->picked = false;
    perk->is_active = false;
    switch (perk->type)
    {   
        case perk_life_bonus:
            perk->frame_rec = (Rectangle){0.0f, 0.0f, 32.0f, 32.0f};
            perk->collider.size = (Vector2){perk->frame_rec.width, perk->frame_rec.height};
            break;
        case perk_speed:
            perk->frame_rec = (Rectangle){32.0f, 0.0f, 32.0f, 32.0f};
            perk->collider.size = (Vector2){perk->frame_rec.width, perk->frame_rec.height};
            break;
        case perk_vshape_firing:
            perk->frame_rec = (Rectangle){64.0f, 0.0f, 32.0f, 32.0f};
            perk->collider.size = (Vector2){perk->frame_rec.width, perk->frame_rec.height};
            break;
        default:
            break;
    }
    return perk;
}

void perk_manager_init()
{
    
    
    for (size_t i = 0; i < perk_LAST; ++i)
    {
        aiv_list_init(&perk_pools[i]);
        for (size_t j = 0; j < PERK_POOL_SIZE; ++j)
        {
            aiv_list_add(&perk_pools[i], create_perk((perk_type_t)i));   
        }
    }
    perk_manager_reset();
}

perk_t* perk_manager_get(perk_type_t type)
{
    int index = (int)type;
    if (aiv_list_size(&perk_pools[index]) > 0)
    {
        perk_t* perk = aiv_list_pop_front(&perk_pools[index]);
        perk_reset(perk);
        update_manager_add(perk, perk_update_callback);
        physic_manager_add(perk, perk->collider, perk_on_collide_callback);
        draw_manager_add(perk, perk_draw_callback);
        return perk;
    }
    return NULL;
    
}

void perk_manager_update()
{
    next_spawn_perks -= GetFrameTime();
    if (next_spawn_perks <= 0)
    {
        perk_manager_reset();
        perk_t* perk = perk_manager_get(GetRandomValue(0, (int)(perk_LAST-1)));
    }
}

void perk_manager_restore(perk_t* perk)
{
    if (!perk->is_active) return;
    perk->is_active = false;
    
    update_manager_remove(perk);
    physic_manager_remove(perk);
    draw_manager_remove(perk);
    aiv_list_add(&perk_pools[(int)perk->type], perk);
}

void perk_manager_reset()
{
    next_spawn_perks = random_float_range(4.0f, 8.0f);
}

void perk_manager_destroy()
{
    for (size_t i = 0; i < all_perks_count; ++i)
        free(all_perks[i]);
    all_perks_count = 0;

    for (size_t i = 0; i < perk_LAST; ++i)
        aiv_list_destroy(&perk_pools[i]);
}
