#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"

typedef struct {
    float x;        /* left edge of the hull */
    float cooldown; /* seconds until the next shot */
    int lives;
    float respawn;  /* seconds left of the pause after a hit */
} Player;

void player_init(Player *player, int lives);
void player_hit(Player *player);
bool player_is_down(const Player *player);
bool player_overlaps(const Player *player, const SDL_Rect *rect);
/* direction is -1, 0 or 1. Returns true when a shot leaves. */
bool player_update(Player *player, float dt, int direction, bool fire);
void player_muzzle(const Player *player, float *x, float *y);
bool player_render(const Player *player, SDL_Renderer *renderer, const Assets *assets);

#endif
