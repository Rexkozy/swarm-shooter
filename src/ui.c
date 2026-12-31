#include "ui.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "config.h"

#define CENTRE (-1) /* x value that centres the text */

/* The only place that renders text. Rebuilds only when it changed. */
static bool text_draw(Assets *assets, SDL_Renderer *renderer, TextId id,
                      const char *string, int x, int y, SDL_Color color)
{
    Text *text = &assets->texts[id];
    if (string[0] == '\0') {
        return true;
    }
    if (text->texture == NULL || strcmp(text->string, string) != 0) {
        SDL_Color white = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderText_Solid(assets->font, string, white);
        if (surface == NULL) {
            fprintf(stderr, "TTF_RenderText_Solid: %s\n", TTF_GetError());
            return false;
        }
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
        int w = surface->w;
        int h = surface->h;
        SDL_FreeSurface(surface);
        if (texture == NULL) {
            fprintf(stderr, "SDL_CreateTextureFromSurface: %s\n", SDL_GetError());
            return false;
        }
        text_destroy(text);
        text->texture = texture;
        text->w = w;
        text->h = h;
        snprintf(text->string, sizeof text->string, "%s", string);
    }
    /* White texture plus colour mod: recolouring costs nothing. */
    SDL_Rect target = {x == CENTRE ? (LOGICAL_W - text->w) / 2 : x, y, text->w, text->h};
    return SDL_SetTextureColorMod(text->texture, color.r, color.g, color.b) == 0 &&
           SDL_RenderCopy(renderer, text->texture, NULL, &target) == 0;
}

bool ui_draw_menu(Assets *assets, SDL_Renderer *renderer, const MenuView *view,
                  const HighScores *scores)
{
    static const char *const labels[MENU_ROWS] = {"DIFFICULTY", "ENEMY SPEED", "LIVES"};
    SDL_Color title = {TITLE_COLOR, 255};
    SDL_Color plain = {TEXT_COLOR, 255};
    /* Fades between grey and white. */
    Uint8 level = (Uint8)(175.0f + 80.0f * sinf(view->time * PROMPT_FADE));
    SDL_Color prompt = {level, level, level, 255};
    char string[32];

    bool ok = text_draw(assets, renderer, TEXT_MENU_TITLE, "SWARM SHOOTER", CENTRE, 8, title);
    /* In the game: keys at y 22, their labels 2 px lower. */
    ok = assets_draw(assets, renderer, SPRITE_KEY_LEFT, 50, 22, plain) && ok;
    ok = assets_draw(assets, renderer, SPRITE_KEY_RIGHT, 62, 22, plain) && ok;
    ok = text_draw(assets, renderer, TEXT_MENU_HELP_MOVE, "MOVE", 77, 24, plain) && ok;
    ok = assets_draw(assets, renderer, SPRITE_KEY_SPACE, 127, 22, plain) && ok;
    ok = text_draw(assets, renderer, TEXT_MENU_HELP_FIRE, "FIRE", 162, 24, plain) && ok;
    /* In this menu. */
    ok = assets_draw(assets, renderer, SPRITE_KEY_UP, 53, 38, plain) && ok;
    ok = assets_draw(assets, renderer, SPRITE_KEY_DOWN, 65, 38, plain) && ok;
    ok = text_draw(assets, renderer, TEXT_MENU_HELP_SELECT, "SELECT", 80, 40, plain) && ok;
    ok = assets_draw(assets, renderer, SPRITE_KEY_LEFT, 144, 38, plain) && ok;
    ok = assets_draw(assets, renderer, SPRITE_KEY_RIGHT, 156, 38, plain) && ok;
    ok = text_draw(assets, renderer, TEXT_MENU_HELP_SET, "SET", 171, 40, plain) && ok;

    for (int row = 0; row < MENU_ROWS; row++) {
        bool selected = row == view->selected;
        snprintf(string, sizeof string, "%c %-11s %s", selected ? '>' : ' ', labels[row],
                 view->values[row]);
        ok = text_draw(assets, renderer, TEXT_MENU_SETTING + row, string, 44, 60 + row * 12,
                       selected ? title : plain) && ok;
    }

    ok = text_draw(assets, renderer, TEXT_MENU_SCORES, "HIGH SCORES", CENTRE, 104, title) && ok;
    /* Two columns of five. */
    for (int i = 0; i < scores->count && i < HIGHSCORE_MAX; i++) {
        int half = HIGHSCORE_MAX / 2;
        snprintf(string, sizeof string, "%2d %-7s%5d", i + 1, scores->entries[i].name,
                 scores->entries[i].score);
        ok = text_draw(assets, renderer, TEXT_MENU_SCORE_ROW + i, string, i < half ? 4 : 128,
                       118 + (i % half) * 10, plain) && ok;
    }
    return text_draw(assets, renderer, TEXT_MENU_PROMPT, "PRESS SPACE TO START", CENTRE, 184,
                     prompt) && ok;
}

bool ui_draw_hud(Assets *assets, SDL_Renderer *renderer, int score, int lives, int wave)
{
    SDL_Color plain = {TEXT_COLOR, 255};
    char string[32];

    snprintf(string, sizeof string, "SCORE %04d", score);
    bool ok = text_draw(assets, renderer, TEXT_HUD_SCORE, string, 4, 4, plain);
    snprintf(string, sizeof string, "WAVE %d", wave);
    ok = text_draw(assets, renderer, TEXT_HUD_WAVE, string, LOGICAL_W - 60, 4, plain) && ok;
    snprintf(string, sizeof string, "LIVES %d", lives);
    ok = text_draw(assets, renderer, TEXT_HUD_LIVES, string, 4, 190, plain) && ok;
    SDL_Color white = {255, 255, 255, 255};
    for (int i = 0; i < lives; i++) {
        SDL_FRect box = {(float)(68 + i * 10), 190.0f, 8.0f, 7.0f};
        ok = assets_draw_box(assets, renderer, SPRITE_LIFE, &box, white) && ok;
    }
    return ok;
}

bool ui_draw_game_over(Assets *assets, SDL_Renderer *renderer, int score, const char *name)
{
    SDL_Color title = {TITLE_COLOR, 255};
    SDL_Color plain = {TEXT_COLOR, 255};
    char string[32];

    snprintf(string, sizeof string, "SCORE %04d", score);
    bool ok = text_draw(assets, renderer, TEXT_OVER_TITLE, "GAME OVER", CENTRE, 60, title);
    ok = text_draw(assets, renderer, TEXT_OVER_SCORE, string, CENTRE, 84, plain) && ok;
    if (name == NULL) {
        return text_draw(assets, renderer, TEXT_OVER_PROMPT, "PRESS SPACE", CENTRE, 130, plain) &&
               ok;
    }
    snprintf(string, sizeof string, "NAME %s_", name);
    ok = text_draw(assets, renderer, TEXT_OVER_NAME, string, CENTRE, 110, title) && ok;
    return text_draw(assets, renderer, TEXT_OVER_PROMPT, "TYPE, THEN ENTER TO SAVE", CENTRE, 130,
                     plain) && ok;
}
