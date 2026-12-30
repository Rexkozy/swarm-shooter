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

bool ui_draw_menu(Assets *assets, SDL_Renderer *renderer, float time)
{
    SDL_Color title = {TITLE_COLOR, 255};
    SDL_Color plain = {TEXT_COLOR, 255};
    /* Fades between grey and white. */
    Uint8 level = (Uint8)(175.0f + 80.0f * sinf(time * PROMPT_FADE));
    SDL_Color prompt = {level, level, level, 255};

    bool ok = text_draw(assets, renderer, TEXT_MENU_TITLE, "SWARM SHOOTER", CENTRE, 44, title);
    ok = text_draw(assets, renderer, TEXT_MENU_MOVE, "LEFT RIGHT  MOVE", CENTRE, 84, plain) && ok;
    ok = text_draw(assets, renderer, TEXT_MENU_FIRE, "SPACE  FIRE", CENTRE, 98, plain) && ok;
    ok = text_draw(assets, renderer, TEXT_MENU_QUIT, "ESC  QUIT", CENTRE, 112, plain) && ok;
    return text_draw(assets, renderer, TEXT_MENU_PROMPT, "PRESS SPACE TO START", CENTRE, 150,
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
    return text_draw(assets, renderer, TEXT_HUD_LIVES, string, 4, 190, plain) && ok;
}

bool ui_draw_game_over(Assets *assets, SDL_Renderer *renderer, int score)
{
    SDL_Color title = {TITLE_COLOR, 255};
    SDL_Color plain = {TEXT_COLOR, 255};
    char string[32];

    snprintf(string, sizeof string, "SCORE %04d", score);
    bool ok = text_draw(assets, renderer, TEXT_OVER_TITLE, "GAME OVER", CENTRE, 70, title);
    ok = text_draw(assets, renderer, TEXT_OVER_SCORE, string, CENTRE, 94, plain) && ok;
    return text_draw(assets, renderer, TEXT_OVER_PROMPT, "PRESS SPACE", CENTRE, 130, plain) && ok;
}
