#include "assets.h"

#include <stdio.h>

#include "config.h"

/* Paths start at the program's folder, not the working directory. */
static bool build_path(char *out, size_t size, const char *relative)
{
    char *base = SDL_GetBasePath();
    int n = snprintf(out, size, "%s%s", base != NULL ? base : "", relative);
    SDL_free(base);
    return n > 0 && (size_t)n < size;
}

bool assets_load(Assets *assets)
{
    char path[1024];
    if (!build_path(path, sizeof path, FONT_FILE)) {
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

void text_destroy(Text *text)
{
    if (text->texture != NULL) {
        SDL_DestroyTexture(text->texture);
    }
    *text = (Text){0};
}

void assets_destroy(Assets *assets)
{
    for (int i = 0; i < TEXT_COUNT; i++) {
        text_destroy(&assets->texts[i]);
    }
    if (assets->font != NULL) {
        TTF_CloseFont(assets->font);
        assets->font = NULL;
    }
}
