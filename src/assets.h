#ifndef ASSETS_H
#define ASSETS_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "config.h"

/* One slot per place on screen, so each is rebuilt only on change. */
typedef enum {
    TEXT_MENU_TITLE,
    TEXT_MENU_HELP_GAME,
    TEXT_MENU_HELP_MENU,
    TEXT_MENU_SETTING, /* first of MENU_ROWS slots */
    TEXT_MENU_SCORES = TEXT_MENU_SETTING + MENU_ROWS,
    TEXT_MENU_SCORE_ROW, /* first of HIGHSCORE_MAX slots */
    TEXT_MENU_PROMPT = TEXT_MENU_SCORE_ROW + HIGHSCORE_MAX,
    TEXT_HUD_SCORE,
    TEXT_HUD_WAVE,
    TEXT_HUD_LIVES,
    TEXT_OVER_TITLE,
    TEXT_OVER_SCORE,
    TEXT_OVER_NAME,
    TEXT_OVER_PROMPT,
    TEXT_COUNT
} TextId;

typedef struct {
    SDL_Texture *texture; /* cached picture of string */
    int w, h;
    char string[32];
} Text;

/* Owns the font and every text texture. */
typedef struct {
    TTF_Font *font;
    Text texts[TEXT_COUNT];
} Assets;

/* Path of a file next to the program. False if it does not fit. */
bool assets_path(char *out, size_t size, const char *relative);
bool assets_load(Assets *assets);
void assets_destroy(Assets *assets);
void text_destroy(Text *text);

#endif
