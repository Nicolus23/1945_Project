#include "UI.h"
#include "game.h"
#include "score.h"
#include "raylib.h"
#include "raymath.h"

#define BLINK_INTERVAL_SPEED_BOOST_TEXT 0.1f
void ui_game_scene_draw(player_t* player)
{
    DrawRectangle(0, 400, SCREEN_WIDTH, 80, DARKGRAY);
    //Progress bar
    DrawTextureRec(atlas, (Rectangle){372.0f, 211.0f, 130.0f, 14.0f}, (Vector2){SCREEN_WIDTH * 0.03f, SCREEN_HEIGHT * 0.93f}, WHITE);
    float ratio = player->energy / player->max_energy;
    ratio = Clamp(ratio, 0.0f, 1.0f);
    DrawRectangle((SCREEN_WIDTH * 0.03f) + 2.0f, (SCREEN_HEIGHT * 0.93f) + 2.0f, (int)(127.0f * ratio), 11.0f, GREEN);
    //Lives
    for (size_t i = 0; i < player->life_count; i++)
    {
        DrawTextureRec(atlas, (Rectangle){136.0f, 202.0f, 32.0f, 32.0f}, (Vector2){SCREEN_WIDTH * 0.05f + i * PLAYER_LIVES_SPRITE_OFFSET, SCREEN_HEIGHT * 0.85f}, WHITE);
    }
    //Banner
    DrawTextureRec(atlas, (Rectangle){703.0f, 404.0f, 115.0f, 58.0f}, (Vector2){SCREEN_WIDTH * 0.8f, SCREEN_HEIGHT * 0.85f}, WHITE);
    //Score
    DrawTextureRec(atlas, (Rectangle){574.0f, 160.0f, 60.0f, 14.0f}, (Vector2){SCREEN_WIDTH * 0.3f, SCREEN_HEIGHT * 0.87f}, WHITE);
    DrawText(TextFormat("%d", score_get()), SCREEN_WIDTH * 0.3f, SCREEN_HEIGHT * 0.9f, 20, YELLOW);
    //Perk
    if (player->is_speed_boost)
    {
        const char* text = "SPEED BOOST";
        int font_size = 20;
        int text_width = MeasureText(text, font_size);

        int phase = (int)(player->speed_boost_timer / BLINK_INTERVAL_SPEED_BOOST_TEXT);
        if ((phase % 2) == 0) return;

        DrawText(text, (SCREEN_WIDTH - text_width) / 2, 400 - font_size - 10, font_size, YELLOW);
    }
    
}


