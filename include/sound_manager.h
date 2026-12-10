#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

typedef enum sfx
{
    sfx_shoot,
    sfx_player_hit,
    sfx_explosion,
    sfx_perk,
    sfx_menu_click,
    sfx_game_over,
    sfx_LAST
}sfx_t;


void sound_manager_init();
void sound_manager_load();
void sound_manager_unload();
void sound_manager_update();
void sound_manager_play_bg_music();
void sound_manager_play_sfx(sfx_t sfx);
void sound_manager_deinit();

#endif //SOUND_MANAGER_H
