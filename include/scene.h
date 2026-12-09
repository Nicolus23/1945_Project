#ifndef SCENE_H
#define SCENE_H
#include <stdbool.h>
typedef enum scene_id
{
    scene_title, scene_game, scene_game_over, scene_LAST
}scene_id_t;

typedef void(*scene_start_function)();
typedef void(*scene_update_function)();
typedef void(*scene_draw_function)();
typedef void(*scene_exit_function)();


typedef struct scene
{
    scene_start_function start;
    scene_update_function update;
    scene_draw_function draw;
    scene_exit_function exit;
    // bool is_playing;
    // scene next_scene;
}scene_t;

void scene_manager_init();
void scene_manager_change(scene_id_t next);
void scene_manager_update();
void scene_manager_draw();
//void scene_manager_exit();

#endif //SCENE_H