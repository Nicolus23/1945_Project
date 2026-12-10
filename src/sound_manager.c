#include "sound_manager.h"
#include "raylib.h"
#include "random.h"
#define SFX_VERSIONS 6
static const char *sfx_paths[sfx_LAST] =
{
    [sfx_shoot] = "resources/sfx_shoot.mp3",
    [sfx_player_hit] = "resources/sfx_player_hit.mp3",
    [sfx_explosion] = "resources/sfx_explosion.mp3",
    [sfx_perk] = "resources/sfx_perk.mp3",
    [sfx_menu_click] = "resources/sfx_menu.mp3",
    [sfx_game_over] = "resources/sfx_game_over.mp3"
};
static float volumes[sfx_LAST] =
{
    [sfx_shoot] = 0.3f,
    [sfx_player_hit] = 0.5f,
    [sfx_explosion] = 0.5f,
    [sfx_perk] = 0.5f,
    [sfx_menu_click] = 0.5f,
    [sfx_game_over] = 0.5f
};
static Music bg_music_track;
static Sound sfx_pools[sfx_LAST][SFX_VERSIONS];
static int sfx_next[sfx_LAST];
void sound_manager_init()
{
    InitAudioDevice();
    sound_manager_load();
}

void sound_manager_load()
{
    bg_music_track = LoadMusicStream("resources/bg_music.mp3");
    for (size_t i = 0; i < sfx_LAST; ++i)
    {
        sfx_pools[i][0] = LoadSound(sfx_paths[i]);
        for (size_t j = 1; j < SFX_VERSIONS; ++j)
        {
            sfx_pools[i][j] = LoadSoundAlias(sfx_pools[i][0]);
        }
        for (size_t v = 0; v < SFX_VERSIONS; ++v)
        {
            SetSoundVolume(sfx_pools[i][v], volumes[v]);
        }
    }
}
void sound_manager_unload()
{
    UnloadMusicStream(bg_music_track);
    for (int i = 0; i < sfx_LAST; ++i)
    {
        for (int v = 1; v < SFX_VERSIONS; ++v)
            UnloadSoundAlias(sfx_pools[i][v]);   
        UnloadSound(sfx_pools[i][0]);            
    }
}

void sound_manager_update()
{   
    UpdateMusicStream(bg_music_track); 
}

void sound_manager_play_bg_music()
{
    PlayMusicStream(bg_music_track);
}

void sound_manager_play_sfx(sfx_t sfx)
{
    Sound sound = sfx_pools[sfx][sfx_next[sfx]];
    sfx_next[sfx] = (sfx_next[sfx] + 1) % SFX_VERSIONS;
    SetSoundPitch(sound, 1.0f + random_float_range(-0.3f, 0.3f));
    PlaySound(sound);
}

void sound_manager_deinit()
{
    sound_manager_unload();
    CloseAudioDevice();
}
