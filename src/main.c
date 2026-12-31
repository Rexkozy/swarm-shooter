#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

#include "assets.h"
#include "audio.h"
#include "config.h"
#include "game.h"

/* Smoke mode: queue a fake key event. */
static void push_key(Uint32 type, SDL_Scancode scancode)
{
    SDL_Event event;
    memset(&event, 0, sizeof event);
    event.type = type;
    event.key.state = (type == SDL_KEYDOWN) ? SDL_PRESSED : SDL_RELEASED;
    event.key.keysym.scancode = scancode;
    event.key.keysym.sym = SDL_GetKeyFromScancode(scancode);
    if (SDL_PushEvent(&event) < 0) {
        fprintf(stderr, "SDL_PushEvent: %s\n", SDL_GetError());
    }
}

/* Scripted input, repeating every 600 ticks. */
static void smoke_push_input(int tick)
{
    if (tick % 3000 == 2900) { /* rarely, so games reach game over */
        push_key(SDL_KEYDOWN, SDL_SCANCODE_ESCAPE);
        push_key(SDL_KEYUP, SDL_SCANCODE_ESCAPE);
    }
    switch (tick % 600) {
    case 10:
        push_key(SDL_KEYDOWN, SDL_SCANCODE_A); /* name entry */
        push_key(SDL_KEYUP, SDL_SCANCODE_A);
        break;
    case 20:
        push_key(SDL_KEYDOWN, SDL_SCANCODE_RETURN);
        push_key(SDL_KEYUP, SDL_SCANCODE_RETURN);
        break;
    case 30:
        push_key(SDL_KEYDOWN, SDL_SCANCODE_SPACE);
        break;
    case 40:
        push_key(SDL_KEYUP, SDL_SCANCODE_SPACE);
        break;
    case 60:
        push_key(SDL_KEYDOWN, SDL_SCANCODE_RIGHT);
        break;
    case 80:
        push_key(SDL_KEYDOWN, SDL_SCANCODE_SPACE); /* held: cooldown */
        break;
    case 220:
        push_key(SDL_KEYUP, SDL_SCANCODE_RIGHT);
        push_key(SDL_KEYDOWN, SDL_SCANCODE_LEFT);
        break;
    case 480:
        push_key(SDL_KEYUP, SDL_SCANCODE_LEFT);
        push_key(SDL_KEYUP, SDL_SCANCODE_SPACE);
        break;
    default:
        break;
    }
}

int main(int argc, char **argv)
{
    int smoke_ticks = 0;
    if (argc == 3 && strcmp(argv[1], "--smoke") == 0) {
        smoke_ticks = atoi(argv[2]);
    }

    /* Zeroed so cleanup knows what exists. */
    int status = EXIT_FAILURE;
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    Assets assets = {0};
    Audio audio = {0};
    Game game = {0};
    game.state = STATE_QUIT;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        goto cleanup;
    }
    if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
        fprintf(stderr, "IMG_Init: %s\n", IMG_GetError());
        goto cleanup;
    }
    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
        goto cleanup;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
    window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED, LOGICAL_W * SCALE,
                              LOGICAL_H * SCALE, SDL_WINDOW_RESIZABLE);
    if (window == NULL) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        goto cleanup;
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        goto cleanup;
    }
    if (SDL_RenderSetLogicalSize(renderer, LOGICAL_W, LOGICAL_H) != 0) {
        fprintf(stderr, "SDL_RenderSetLogicalSize: %s\n", SDL_GetError());
        goto cleanup;
    }
    /* Needed for fading particles and stars. */
    if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) != 0) {
        fprintf(stderr, "SDL_SetRenderDrawBlendMode: %s\n", SDL_GetError());
        goto cleanup;
    }
    audio_init(&audio); /* a failure only means silence */
    if (!assets_load(&assets, renderer) || !game_init(&game, smoke_ticks > 0)) {
        goto cleanup;
    }

    Uint64 previous = SDL_GetPerformanceCounter();
    double accumulator = 0.0;
    int ticks = 0;
    while (game.state != STATE_QUIT) {
        if (smoke_ticks > 0) {
            smoke_push_input(ticks);
        }
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            game_handle_event(&game, &event);
        }

        if (smoke_ticks > 0) {
            accumulator = TICK_SECONDS; /* one tick a frame */
        } else {
            Uint64 now = SDL_GetPerformanceCounter();
            double elapsed = (double)(now - previous) /
                             (double)SDL_GetPerformanceFrequency();
            previous = now;
            accumulator += elapsed > MAX_FRAME_SECONDS ? MAX_FRAME_SECONDS : elapsed;
        }
        while (accumulator >= TICK_SECONDS) {
            game_update(&game, (float)TICK_SECONDS);
            accumulator -= TICK_SECONDS;
            ticks++;
        }
        audio_play(&audio, game.sounds);
        game.sounds = 0;

        game_render(&game, renderer, &assets);
        SDL_RenderPresent(renderer);
        if (smoke_ticks > 0) {
            if (ticks >= smoke_ticks) {
                game.state = STATE_QUIT;
            }
        } else {
            SDL_Delay(1); /* vsync may be missing */
        }
    }
    status = EXIT_SUCCESS;

cleanup:
    /* Reverse order. */
    game_destroy(&game);
    audio_destroy(&audio);
    assets_destroy(&assets); /* before the renderer and TTF_Quit */
    if (renderer != NULL) {
        SDL_DestroyRenderer(renderer);
    }
    if (window != NULL) {
        SDL_DestroyWindow(window);
    }
    if (TTF_WasInit()) {
        TTF_Quit();
    }
    IMG_Quit();
    Mix_Quit();
    SDL_Quit();
    return status;
}
