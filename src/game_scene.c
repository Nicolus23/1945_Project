#include "game_scene.h"
#include "score.h"
#include "player.h"
#include "update_manager.h"
#include "physic_manager.h"
#include "draw_manager.h"
#include "enemy_manager.h"
#include "bullet_manager.h"
#include "perk_manager.h"
#include "UI.h"
#include "enemy.h"
#include "sound_manager.h"
player_t player;
#define GAME_OVER_DELAY 3.0f
static float game_over_delay_counter;
static void check_player(player_t* player)
{
    if (player->is_dead)
    {
        game_over_delay_counter += GetFrameTime();
        if (game_over_delay_counter >= GAME_OVER_DELAY)
        {
            scene_manager_change(scene_game_over);
        }
    }
}

static void start()
{
    game_over_delay_counter = 0.0f;
    score_reset();
    player_init(&player);
    enemy_set_target(&player.position, (Vector2){player.frame_rec.width, player.frame_rec.height});
    enemy_manager_reset();
    perk_manager_reset();
    sound_manager_play_bg_music();
}

static void update()
{
    update_manager_update();
    physic_manager_check_collisions();
    check_player(&player);
    enemy_manager_update();
    perk_manager_update();
    sound_manager_update();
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

