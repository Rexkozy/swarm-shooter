#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"
#include "highscore.h"

/* What the menu shows; one value string per settings row. */
typedef struct {
    int selected;
    const char *values[MENU_ROWS];
    float time; /* seconds, drives the prompt fade */
} MenuView;

/* Assets is not const: drawing text updates its cache. */
bool ui_draw_menu(Assets *assets, SDL_Renderer *renderer, const MenuView *view,
                  const HighScores *scores);
bool ui_draw_hud(Assets *assets, SDL_Renderer *renderer, int score, int lives, int wave);
/* name is NULL when the score did not reach the table. */
bool ui_draw_game_over(Assets *assets, SDL_Renderer *renderer, int score, const char *name);

#endif
