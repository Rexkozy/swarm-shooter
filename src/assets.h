#ifndef ASSETS_H
#define ASSETS_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "config.h"

/* The two frames of an enemy must stay next to each other. */
typedef enum {
    SPRITE_TOP_0,
    SPRITE_TOP_1,
    SPRITE_MID_0,
    SPRITE_MID_1,
    SPRITE_LOW_0,
    SPRITE_LOW_1,
    SPRITE_EXPLOSION,
    SPRITE_PLAYER,
    SPRITE_BONUS,
    SPRITE_KEY_LEFT,
    SPRITE_KEY_RIGHT,
    SPRITE_KEY_UP,
    SPRITE_KEY_DOWN,
    SPRITE_KEY_SPACE,
    SPRITE_COUNT
} SpriteId;

/* One slot per place on screen, so each is rebuilt only on change. */
typedef enum {
    TEXT_MENU_TITLE,
    TEXT_MENU_HELP_MOVE,
    TEXT_MENU_HELP_FIRE,
    TEXT_MENU_HELP_SELECT,
    TEXT_MENU_HELP_SET,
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

typedef struct {
    SDL_Texture *texture; /* white, tinted when drawn */
    int w, h;
} Sprite;

/* Owns the font, every sprite and every text texture. */
typedef struct {
    Sprite sprites[SPRITE_COUNT];
    TTF_Font *font;
    Text texts[TEXT_COUNT];
} Assets;

/* Path of a file next to the program. False if it does not fit. */
bool assets_path(char *out, size_t size, const char *relative);
bool assets_load(Assets *assets, SDL_Renderer *renderer);
bool assets_draw(const Assets *assets, SDL_Renderer *renderer, SpriteId id, int x, int y,
                 SDL_Color color);
void assets_destroy(Assets *assets);
void text_destroy(Text *text);

#endif
