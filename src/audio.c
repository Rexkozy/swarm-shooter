#include "audio.h"

#include <stdio.h>
#include <SDL2/SDL.h>

#include "assets.h"
#include "config.h"

bool audio_init(Audio *audio)
{
    static const char *const files[SOUND_COUNT] = {
        [SOUND_SHOT] = ART_DIR "sfx_laser1.ogg",
        [SOUND_BOMB] = ART_DIR "sfx_laser2.ogg",
        [SOUND_ARMOUR] = ART_DIR "sfx_shieldDown.ogg",
        [SOUND_ENEMY_DOWN] = ART_DIR "sfx_zap.ogg",
        [SOUND_PLAYER_DOWN] = ART_DIR "sfx_lose.ogg",
        [SOUND_BONUS] = ART_DIR "sfx_twoTone.ogg",
        [SOUND_WAVE] = ART_DIR "sfx_shieldUp.ogg",
    };

    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "no sound, SDL_InitSubSystem: %s\n", SDL_GetError());
        return false;
    }
    audio->subsystem = true;
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, 2, 1024) != 0) {
        fprintf(stderr, "no sound, Mix_OpenAudio: %s\n", Mix_GetError());
        return false;
    }
    audio->device = true;

    bool ok = true;
    for (int i = 0; i < SOUND_COUNT; i++) {
        char path[1024];
        if (assets_path(path, sizeof path, files[i])) {
            audio->chunks[i] = Mix_LoadWAV(path);
        }
        if (audio->chunks[i] == NULL) {
            fprintf(stderr, "Mix_LoadWAV %s: %s\n", files[i], Mix_GetError());
            ok = false; /* that one sound stays silent */
            continue;
        }
        Mix_VolumeChunk(audio->chunks[i], i == SOUND_BOMB ? SOUND_QUIET_VOLUME : SOUND_VOLUME);
    }
    return ok;
}

void audio_play(const Audio *audio, unsigned events)
{
    if (!audio->device) {
        return;
    }
    for (int i = 0; i < SOUND_COUNT; i++) {
        if ((events & (1u << i)) != 0 && audio->chunks[i] != NULL) {
            /* -1 on busy channels: dropping a sound is harmless. */
            Mix_PlayChannel(-1, audio->chunks[i], 0);
        }
    }
}

void audio_destroy(Audio *audio)
{
    if (audio->device) {
        Mix_HaltChannel(-1); /* a playing chunk must not be freed */
    }
    for (int i = 0; i < SOUND_COUNT; i++) {
        if (audio->chunks[i] != NULL) {
            Mix_FreeChunk(audio->chunks[i]);
            audio->chunks[i] = NULL;
        }
    }
    if (audio->device) {
        Mix_CloseAudio();
        audio->device = false;
    }
    if (audio->subsystem) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        audio->subsystem = false;
    }
}
