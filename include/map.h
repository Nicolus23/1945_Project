#ifndef MAP
#define MAP
#include "raylib.h"
#include "stdint.h"

#define MAP_TILE_SIZE 32
#define MAP_TILE_SPEED 70
#define MAP_MAX_ISLAND_ON_SCREEN 3

typedef struct tile
{
    Vector2 position;
    uint8_t id;
}tile_t;


typedef struct island
{
    Rectangle frame_rec;
    Vector2 position;
    bool is_active;
}island_t;


typedef struct map
{
    tile_t* tiles_head;
    tile_t* tiles_tail;   
    uint32_t tile_count;
    // uint8_t tiles_x;
    // uint8_t tiles_y;

    island_t islands[MAP_MAX_ISLAND_ON_SCREEN];
    float scroll_y;
    uint8_t tiles_x;
    uint8_t tiles_y;
    float next_island;
} map_t;



void map_init(map_t* map);
void map_update(map_t* map);
void map_draw(map_t* map, Texture2D* atlas);
void map_destroy(map_t* map);


#endif //MAP