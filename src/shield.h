#ifndef SHIELD_H
#define SHIELD_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "config.h"

typedef struct {
    int x, y; /* top left */
    Uint8 hp[SHIELD_ROWS][SHIELD_COLS]; /* 0 is a hole */
} Shield;

void shield_init(Shield *shield, int x, int y);
/* Returns false when the projectile only crosses holes. */
bool shield_hit(Shield *shield, const SDL_Rect *projectile, bool moving_down);
void shield_erase(Shield *shield, const SDL_Rect *area);
bool shield_render(const Shield *shield, SDL_Renderer *renderer);

#endif
