#ifndef UI_H
#define UI_H
#include "player.h"
#include "raylib.h"
#define PLAYER_LIVES_SPRITE_OFFSET 40

typedef void (*on_button_pressed_function)();

typedef struct button
{
    Rectangle frame_rec;
    Rectangle dst_rec;
    on_button_pressed_function on_button_pressed;
    Color base_color;
    Color hover_color;
    Color current_color;
}button_t;

void ui_game_scene_draw(player_t* player);

#endif //UI_H