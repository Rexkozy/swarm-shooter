#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"

/* Assets is not const: drawing text updates its cache. */
bool ui_draw_menu(Assets *assets, SDL_Renderer *renderer, float time);
bool ui_draw_hud(Assets *assets, SDL_Renderer *renderer, int score, int lives, int wave);
bool ui_draw_game_over(Assets *assets, SDL_Renderer *renderer, int score);

#endif
