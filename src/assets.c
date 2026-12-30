#include "assets.h"

#include <stdio.h>

#include "config.h"

bool assets_path(char *out, size_t size, const char *relative)
{
    char *base = SDL_GetBasePath();
    int n = snprintf(out, size, "%s%s", base != NULL ? base : "", relative);
    SDL_free(base);
    return n > 0 && (size_t)n < size;
}

static bool load_sprite(Sprite *sprite, SDL_Renderer *renderer, const char *name)
{
    char relative[128];
    char path[1024];
    snprintf(relative, sizeof relative, "%s%s.png", SPRITE_DIR, name);
    if (!assets_path(path, sizeof path, relative)) {
        fprintf(stderr, "path too long: %s\n", relative);
        return false;
    }
    sprite->texture = IMG_LoadTexture(renderer, path);
    if (sprite->texture == NULL) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", IMG_GetError());
        return false;
    }
    if (SDL_QueryTexture(sprite->texture, NULL, NULL, &sprite->w, &sprite->h) != 0) {
        fprintf(stderr, "SDL_QueryTexture: %s\n", SDL_GetError());
        return false;
    }
    return true;
}

bool assets_load(Assets *assets, SDL_Renderer *renderer)
{
    static const char *const names[SPRITE_COUNT] = {
        [SPRITE_TOP_0] = "top_0",         [SPRITE_TOP_1] = "top_1",
        [SPRITE_MID_0] = "mid_0",         [SPRITE_MID_1] = "mid_1",
        [SPRITE_LOW_0] = "low_0",         [SPRITE_LOW_1] = "low_1",
        [SPRITE_EXPLOSION] = "explosion", [SPRITE_PLAYER] = "player",
        [SPRITE_BONUS] = "bonus",         [SPRITE_KEY_LEFT] = "key_left",
        [SPRITE_KEY_RIGHT] = "key_right", [SPRITE_KEY_UP] = "key_up",
        [SPRITE_KEY_DOWN] = "key_down",   [SPRITE_KEY_SPACE] = "key_space",
    };
    /* On failure the caller's assets_destroy frees what did load. */
    for (int i = 0; i < SPRITE_COUNT; i++) {
        if (!load_sprite(&assets->sprites[i], renderer, names[i])) {
            return false;
        }
    }

    char path[1024];
    if (!assets_path(path, sizeof path, FONT_FILE)) {
        fprintf(stderr, "path too long: %s\n", FONT_FILE);
        return false;
    }
    assets->font = TTF_OpenFont(path, FONT_SIZE);
    if (assets->font == NULL) {
        fprintf(stderr, "TTF_OpenFont: %s\n", TTF_GetError());
        return false;
    }
    return true;
}

bool assets_draw(const Assets *assets, SDL_Renderer *renderer, SpriteId id, int x, int y,
                 SDL_Color color)
{
    const Sprite *sprite = &assets->sprites[id];
    SDL_Rect target = {x, y, sprite->w, sprite->h};
    return SDL_SetTextureColorMod(sprite->texture, color.r, color.g, color.b) == 0 &&
           SDL_RenderCopy(renderer, sprite->texture, NULL, &target) == 0;
}

void text_destroy(Text *text)
{
    if (text->texture != NULL) {
        SDL_DestroyTexture(text->texture);
    }
    *text = (Text){0};
}

void assets_destroy(Assets *assets)
{
    for (int i = 0; i < SPRITE_COUNT; i++) {
        if (assets->sprites[i].texture != NULL) {
            SDL_DestroyTexture(assets->sprites[i].texture);
            assets->sprites[i].texture = NULL;
        }
    }
    for (int i = 0; i < TEXT_COUNT; i++) {
        text_destroy(&assets->texts[i]);
    }
    if (assets->font != NULL) {
        TTF_CloseFont(assets->font);
        assets->font = NULL;
    }
}
