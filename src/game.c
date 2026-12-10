#include "game.h"
#include "scene.h"
#include "graphics.h"
#include "player.h"
#include "bullet.h"
#include "map.h"
#include <stdio.h>
#include <stdlib.h>
#include "bullet_manager.h"
#include "enemy_manager.h"
#include "perk_manager.h"
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
#include "UI.h"
#include <stdbool.h>
#include "random.h"
#include "sound_manager.h"
const int16_t SCREEN_WIDTH = 640;
const int16_t SCREEN_HEIGHT = 480;
const int16_t SCREEN_CENTER_WIDTH = 320;
const int16_t SCREEN_CENTER_HEIGHT = 240; 
bool quit_requested = false;
Texture2D atlas; 
Texture2D atlas_perk;

char title_buffer[100];
map_t map;

void game_init()
{
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "1945");  
    const char* appDir = GetApplicationDirectory();   
    TraceLog(LOG_INFO, "App directory %s", appDir);
    ChangeDirectory(appDir);
    validateTexture(&atlas, "resources/1945_atlas.png");
    validateTexture(&atlas_perk, "resources/perks_strip.png");
    sound_manager_init();
    random_init();
    map_init(&map);
    
    update_manager_init();
    physic_manager_init();
    draw_manager_init();
    
    bullet_manager_init();
    enemy_manager_init();
    perk_manager_init();

    scene_manager_init();
    scene_manager_change(scene_title);

    SetTargetFPS(60);               
}
void game_loop()
{
    while (!WindowShouldClose() && !quit_requested)
    {
        sprintf(title_buffer, "FPS: %d", GetFPS());
        SetWindowTitle(title_buffer);
        
        map_update(&map);
        scene_manager_update();
        

        BeginDrawing();

            ClearBackground(BLUE);
            map_draw(&map, &atlas);
            
            
            scene_manager_draw();
        EndDrawing();
    }
    // scene_manager_exit();
    bullet_manager_destroy();
    enemy_manager_destroy();
    perk_manager_destroy();
    update_manager_destroy();
    physic_manager_destroy();
    draw_manager_destroy();
    map_destroy(&map);
    UnloadTexture(atlas);
    UnloadTexture(atlas_perk);
    sound_manager_deinit();
    CloseWindow();  
}

