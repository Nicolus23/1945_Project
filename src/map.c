#include "map.h"
#include "game.h"
#include <stdlib.h>
#include <math.h>

static const Rectangle island_frames[3] =
{
    {103.0f, 499.0f, 64.0f, 64.0f},
    {169.0f, 499.0f, 63.0f, 64.0f},
    {233.0f, 499.0f, 64.0f, 64.0f}
};

static void island_spawn(map_t* map)
{
    for (size_t i = 0; i < MAP_MAX_ISLAND_ON_SCREEN; ++i)
    {
        island_t* tmp = &map->islands[i];
        if (tmp->is_active)
        {
            continue;
        }
        tmp->frame_rec = island_frames[GetRandomValue(0, 2)];
        tmp->position = (Vector2){GetRandomValue(0, (int)(SCREEN_WIDTH - tmp->frame_rec.width)), - tmp->frame_rec.height};
        tmp->is_active = true;
        return;
    }
    
}


void map_init(map_t* map)
{
    map->tiles_x = SCREEN_WIDTH / MAP_TILE_SIZE; 
    map->tiles_y = SCREEN_HEIGHT / MAP_TILE_SIZE;
    map->tile_count = map->tiles_x * map->tiles_y;
    map->tiles_head = (tile_t*)malloc(sizeof(tile_t) * map->tile_count);
    map->tiles_tail = (tile_t*)malloc(sizeof(tile_t) * map->tile_count);
    for (uint8_t y = 0; y < map->tiles_y; ++y)
    {
        for (uint8_t x = 0; x < map->tiles_x; ++x)
        {
            map->tiles_head[y * map->tiles_x + x].position = (Vector2){x * MAP_TILE_SIZE, y * MAP_TILE_SIZE};  
            map->tiles_head[y * map->tiles_x + x].id = 0; 
            map->tiles_tail[y * map->tiles_x + x].position = (Vector2){x * MAP_TILE_SIZE, -SCREEN_HEIGHT + y * MAP_TILE_SIZE};
            map->tiles_tail[y * map->tiles_x + x].id = 0;
        }
    }

    for (int i = 0; i < MAP_MAX_ISLAND_ON_SCREEN; ++i)
    {
        map->islands[i].is_active = false;
    }
    map->next_island = GetRandomValue(1, 3);

}
void map_update(map_t* map)
{
    for (size_t i = 0; i < map->tile_count; ++i)
    {
        map->tiles_head[i].position.y += MAP_TILE_SPEED * GetFrameTime();
        if (map->tiles_head[i].position.y >= SCREEN_HEIGHT)
        {
            map->tiles_head[i].position.y -= SCREEN_HEIGHT * 2;
        }
        map->tiles_tail[i].position.y += MAP_TILE_SPEED * GetFrameTime();
        if (map->tiles_tail[i].position.y >= SCREEN_HEIGHT)
        {
            map->tiles_tail[i].position.y -= SCREEN_HEIGHT * 2;
        }
    }

    map->next_island -= GetFrameTime();
    if (map->next_island <= 0.0f)
    {
        map->next_island = GetRandomValue(3, 8);   
        island_spawn(map);
    }

    for (int i = 0; i < MAP_MAX_ISLAND_ON_SCREEN; ++i)
    {
        island_t* tmp = &map->islands[i];
        if (!tmp->is_active) continue;

        tmp->position.y += MAP_TILE_SPEED * GetFrameTime();
        if (tmp->position.y >= SCREEN_HEIGHT)
        {
            tmp->is_active = false;             
        }
    }
}
void map_draw(map_t* map, Texture2D* atlas)
{
    Rectangle frame = (Rectangle){268,367,MAP_TILE_SIZE, MAP_TILE_SIZE};
    for (uint8_t y = 0; y < map->tiles_y; ++y)
    {
        for (uint8_t x = 0; x < map->tiles_x; ++x)
        {
            int index = y * map->tiles_x + x;
            Vector2 head = map->tiles_head[index].position;
            Vector2 tail = map->tiles_tail[index].position;
            // DrawTextureRec(*atlas, (Rectangle){268,367,MAP_TILE_SIZE, MAP_TILE_SIZE}, map->tiles_head[y * map->tiles_x + x].position, WHITE);   
            // DrawTextureRec(*atlas, (Rectangle){268,367,MAP_TILE_SIZE, MAP_TILE_SIZE}, map->tiles_tail[y * map->tiles_x + x].position, WHITE);
            DrawTextureRec(*atlas, frame, (Vector2){head.x, floorf(head.y)}, WHITE);   
            DrawTextureRec(*atlas, frame, (Vector2){tail.x, floorf(tail.y)}, WHITE);   
        }
    }

    for (size_t i = 0; i < MAP_MAX_ISLAND_ON_SCREEN; ++i)
    {
        island_t* tmp = &map->islands[i];
        if(!tmp->is_active) continue;
        DrawTextureRec(*atlas, tmp->frame_rec, (Vector2){tmp->position.x, (float)(int)tmp->position.y}, WHITE);
    }
    
}
void map_destroy(map_t* map)//
{
    free(map->tiles_head);
    free(map->tiles_tail);
}