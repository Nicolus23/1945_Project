#include "game_over_scene.h"
#include "raylib.h"
#include "game.h"
#include "score.h"
#include "sound_manager.h"
float timer;

static void start()
{
    timer = 0.0f;
    sound_manager_play_sfx(sfx_game_over);
}

static void update()
{
    timer += GetFrameTime();
    if (timer >= 3.0f)
    {
        quit_requested = true;
    }
}

static void draw()
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, BLACK);

    Rectangle src = {303.0f, 520.0f, 96.0f, 13.0f};
    float scale = 3.0f;
    float w = src.width * scale;
    float h = src.height * scale;
    Rectangle dst = {SCREEN_CENTER_WIDTH, SCREEN_CENTER_HEIGHT, w, h };
    DrawTexturePro(atlas, src, dst, (Vector2){w * 0.5f, h * 0.5f}, 0.0f, WHITE);
    DrawText(TextFormat("SCORE %06d", score_get()), SCREEN_CENTER_WIDTH - 80, SCREEN_CENTER_HEIGHT + 50, 24, WHITE);
}

static void exit() {}

scene_t game_over_scene_create()
{
    return (scene_t){start, update, draw, exit};
}
