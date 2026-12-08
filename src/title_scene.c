#include "title_scene.h"
#include "raylib.h"
#include "game.h"
#include "scene.h"
#include "UI.h"
#include <stdbool.h>
#define TITLE_MENU_X SCREEN_CENTER_WIDTH - 93.0f
button_t start_game_button;
button_t quit_button;
static void start()
{
    start_game_button.frame_rec = (Rectangle){582.0f, 390.0f, 93.0f, 13.0f};
    start_game_button.dst_rec = (Rectangle){TITLE_MENU_X, SCREEN_CENTER_HEIGHT, start_game_button.frame_rec.width * 2.0f, start_game_button.frame_rec.height * 2.0f};
    start_game_button.on_button_pressed = on_start_game_button_pressed;
    start_game_button.base_color = WHITE;
    start_game_button.hover_color = YELLOW;
    start_game_button.current_color = start_game_button.base_color;

    quit_button.frame_rec = (Rectangle){581.0f, 462.0f, 41.0f, 13.0f};
    quit_button.dst_rec = (Rectangle){TITLE_MENU_X, SCREEN_HEIGHT * 0.6f, quit_button.frame_rec.width * 2.0f, quit_button.frame_rec.height * 2.0f};
    quit_button.on_button_pressed = on_quit_button_pressed;
    quit_button.base_color = WHITE;
    quit_button.hover_color = RED;
    quit_button.current_color = quit_button.base_color;

}

static void update()
{
    // if (IsKeyReleased(KEY_ENTER))
    // {
    //     scene_manager_change(scene_game);
    // }

    if(CheckCollisionPointRec(GetMousePosition(), start_game_button.dst_rec))
    {
        start_game_button.current_color = start_game_button.hover_color;
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            start_game_button.on_button_pressed();
        }
    }
    else
    {
        start_game_button.current_color = start_game_button.base_color;
    }

    if (CheckCollisionPointRec(GetMousePosition(), quit_button.dst_rec))
    {
        quit_button.current_color = quit_button.hover_color;
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            quit_button.on_button_pressed();
        }
    }
    else
    {
        quit_button.current_color = quit_button.base_color;
    }    
}

static void draw()
{
    DrawTextureRec(atlas, (Rectangle){102.0f, 576.0f, 278.0f, 141.0f}, (Vector2){TITLE_MENU_X, SCREEN_HEIGHT * 0.2f}, WHITE);
    DrawTexturePro(atlas, start_game_button.frame_rec, start_game_button.dst_rec, (Vector2){0}, 0.0f, start_game_button.current_color);
    DrawTexturePro(atlas, quit_button.frame_rec, quit_button.dst_rec, (Vector2){0}, 0.0f, quit_button.current_color);
}

static void exit()
{

}

scene_t title_scene_create()
{
    return (scene_t){start, update, draw, exit};
} 

void on_start_game_button_pressed()
{
    scene_manager_change(scene_game);
}

void on_quit_button_pressed()
{
    quit_requested = true;
}
