#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <SDL2/SDL_mixer.h>

typedef enum {
    SOUND_SHOT,
    SOUND_BOMB,
    SOUND_ARMOUR,
    SOUND_ENEMY_DOWN,
    SOUND_PLAYER_DOWN,
    SOUND_BONUS,
    SOUND_WAVE,
    SOUND_COUNT
} SoundId;

/* Owns the audio device and every loaded sound. */
typedef struct {
    bool subsystem; /* SDL audio was started */
    bool device;    /* the mixer is open */
    Mix_Chunk *chunks[SOUND_COUNT];
} Audio;

/* False means no sound; the game runs without it. */
bool audio_init(Audio *audio);
/* events has bit (1u << id) set for every sound to start. */
void audio_play(const Audio *audio, unsigned events);
void audio_destroy(Audio *audio);

#endif
