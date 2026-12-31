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

typedef struct {
    const char *file;
    bool smooth; /* detailed art is drawn smaller than its file */
} SpriteFile;

static bool load_sprite(Sprite *sprite, SDL_Renderer *renderer, const SpriteFile *source)
{
    char path[1024];
    if (!assets_path(path, sizeof path, source->file)) {
        fprintf(stderr, "path too long: %s\n", source->file);
        return false;
    }
    sprite->texture = IMG_LoadTexture(renderer, path);
    if (sprite->texture == NULL) {
        fprintf(stderr, "IMG_LoadTexture: %s\n", IMG_GetError());
        return false;
    }
    if (SDL_QueryTexture(sprite->texture, NULL, NULL, &sprite->w, &sprite->h) != 0 ||
        (source->smooth && SDL_SetTextureScaleMode(sprite->texture, SDL_ScaleModeLinear) != 0)) {
        fprintf(stderr, "%s: %s\n", source->file, SDL_GetError());
        return false;
    }
    return true;
}

bool assets_load(Assets *assets, SDL_Renderer *renderer)
{
    static const SpriteFile files[SPRITE_COUNT] = {
        [SPRITE_ENEMY_TOP] = {ART_DIR "enemy_top.png", true},
        [SPRITE_ENEMY_MID] = {ART_DIR "enemy_mid.png", true},
        [SPRITE_ENEMY_LOW] = {ART_DIR "enemy_low.png", true},
        [SPRITE_PLAYER] = {ART_DIR "player.png", true},
        [SPRITE_BONUS] = {ART_DIR "bonus.png", true},
        [SPRITE_SHOT] = {ART_DIR "shot.png", true},
        [SPRITE_BOMB] = {ART_DIR "bomb.png", true},
        [SPRITE_ARMOUR] = {ART_DIR "armour.png", true},
        [SPRITE_LIFE] = {ART_DIR "life.png", true},
        [SPRITE_BACKGROUND] = {ART_DIR "background.png", false},
        [SPRITE_KEY_LEFT] = {KEY_DIR "key_left.png", false},
        [SPRITE_KEY_RIGHT] = {KEY_DIR "key_right.png", false},
        [SPRITE_KEY_UP] = {KEY_DIR "key_up.png", false},
        [SPRITE_KEY_DOWN] = {KEY_DIR "key_down.png", false},
        [SPRITE_KEY_SPACE] = {KEY_DIR "key_space.png", false},
    };
    /* On failure the caller's assets_destroy frees what did load. */
    for (int i = 0; i < SPRITE_COUNT; i++) {
        if (!load_sprite(&assets->sprites[i], renderer, &files[i])) {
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
    SDL_FRect box = {(float)x, (float)y, (float)sprite->w, (float)sprite->h};
    return assets_draw_box(assets, renderer, id, &box, color);
}

bool assets_draw_box(const Assets *assets, SDL_Renderer *renderer, SpriteId id,
                     const SDL_FRect *box, SDL_Color color)
{
    const Sprite *sprite = &assets->sprites[id];
    float scale_x = box->w / (float)sprite->w;
    float scale_y = box->h / (float)sprite->h;
    float scale = scale_x < scale_y ? scale_x : scale_y;
    float w = (float)sprite->w * scale;
    float h = (float)sprite->h * scale;
    SDL_FRect target = {box->x + (box->w - w) / 2.0f, box->y + (box->h - h) / 2.0f, w, h};
    /* White keeps the picture's own colours. */
    return SDL_SetTextureColorMod(sprite->texture, color.r, color.g, color.b) == 0 &&
           SDL_SetTextureAlphaMod(sprite->texture, color.a) == 0 &&
           SDL_RenderCopyF(renderer, sprite->texture, NULL, &target) == 0;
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
