#include "scene.h"
#include "title_scene.h"
#include "game_scene.h"
#include "game_over_scene.h"
#include <stddef.h>
scene_t scenes[scene_LAST];
scene_t* current_scene = NULL;
void scene_manager_init()
{
    scenes[scene_title] = title_scene_create();
    scenes[scene_game] = game_scene_create();  
    scenes[scene_game_over] = game_over_scene_create();
}

void scene_manager_change(scene_id_t next)
{
    if (current_scene)
    {
        current_scene->exit();
    }
    current_scene = &scenes[next];
    current_scene->start();    
}

void scene_manager_update()
{
    current_scene->update();
}

void scene_manager_draw()
{
    current_scene->draw();
}

// void scene_manager_exit()
// {
//     if (current_scene)
//     {
//         current_scene->exit;
//     }
// }
