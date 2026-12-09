#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#include "raylib.h"

extern const int16_t SCREEN_WIDTH;
extern const int16_t SCREEN_HEIGHT; 
extern const int16_t SCREEN_CENTER_WIDTH;
extern const int16_t SCREEN_CENTER_HEIGHT;
extern Texture2D atlas;
extern Texture2D atlas_perk;
extern bool quit_requested;
void game_init();
void game_loop();




#endif //GAME_H