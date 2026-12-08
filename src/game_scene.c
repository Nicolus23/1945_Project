#include "game_scene.h"
#include "score.h"
#include "player.h"
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
#include "enemy_manager.h"
#include "UI.h"
player_t player;
static void start()
{
    score_reset();
    player_init(&player);
    enemy_manager_reset();
}

static void update()
{
    update_manager_update();
    physic_manager_check_collisions();
    enemy_manager_update();
}

static void draw()
{
    draw_manager_draw();
    ui_game_scene_draw(&player);
}

static void exit()
{

}

scene_t game_scene_create()
{
    return (scene_t){start, update, draw, exit};
}