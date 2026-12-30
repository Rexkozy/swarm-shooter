#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "config.h"
#include "ui.h"

static void set_state(Game *game, GameState state)
{
    game->state = state;
    game->state_time = 0.0f;
}

static void release_keys(Game *game)
{
    game->key_left = false;
    game->key_right = false;
    game->key_fire = false;
}

static void start_game(Game *game)
{
    release_keys(game);
    /* One life in smoke mode, so game over is reached. */
    player_init(&game->player, game->smoke ? 1 : PLAYER_LIVES);
    bullets_clear(&game->bullets);
    game->score = 0;
    game->wave = 1;
    swarm_init(&game->swarm, game->wave);
    for (int i = 0; i < SHIELD_COUNT; i++) {
        shield_init(&game->shields[i], SHIELD_FIRST_X + i * SHIELD_PITCH_X, SHIELD_Y);
    }
    memset(game->ground, 1, sizeof game->ground);
    set_state(game, STATE_PLAYING);
}

static void set_held_key(Game *game, SDL_Scancode key, bool down)
{
    if (key == SDL_SCANCODE_LEFT) {
        game->key_left = down;
    } else if (key == SDL_SCANCODE_RIGHT) {
        game->key_right = down;
    } else if (key == SDL_SCANCODE_SPACE) {
        game->key_fire = down;
    }
}

bool game_init(Game *game, bool smoke)
{
    game->smoke = smoke;
    srand(smoke ? 1u : (unsigned)time(NULL));
    set_state(game, STATE_MENU);
    return true;
}

void game_destroy(Game *game)
{
    game->state = STATE_QUIT;
}

static void handle_key_down(Game *game, SDL_Scancode key)
{
    switch (game->state) {
    case STATE_MENU:
        if (key == SDL_SCANCODE_SPACE) {
            start_game(game);
        } else if (key == SDL_SCANCODE_ESCAPE) {
            set_state(game, STATE_QUIT);
        }
        break;
    case STATE_PLAYING:
        if (key == SDL_SCANCODE_ESCAPE) {
            set_state(game, STATE_MENU);
        } else {
            set_held_key(game, key, true);
        }
        break;
    case STATE_GAME_OVER:
        if (key == SDL_SCANCODE_SPACE || key == SDL_SCANCODE_ESCAPE) {
            set_state(game, STATE_MENU);
        }
        break;
    case STATE_QUIT:
        break;
    }
}

void game_handle_event(Game *game, const SDL_Event *event)
{
    if (event->type == SDL_QUIT) {
        set_state(game, STATE_QUIT);
    } else if (event->type == SDL_KEYDOWN && event->key.repeat == 0) {
        handle_key_down(game, event->key.keysym.scancode);
    } else if (event->type == SDL_KEYUP) {
        set_held_key(game, event->key.keysym.scancode, false);
    } else if (event->type == SDL_WINDOWEVENT &&
               event->window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
        release_keys(game); /* the key-up would go elsewhere */
    }
}

static bool hit_shields(Game *game, const SDL_Rect *rect, bool moving_down)
{
    for (int i = 0; i < SHIELD_COUNT; i++) {
        if (shield_hit(&game->shields[i], rect, moving_down)) {
            return true;
        }
    }
    return false;
}

/* Returns true when the bomb met intact ground and cut a gap. */
static bool hit_ground(Game *game, const SDL_Rect *rect)
{
    if (rect->y + rect->h <= GROUND_Y || rect->y >= GROUND_Y + GROUND_H) {
        return false;
    }
    int centre = rect->x + rect->w / 2;
    if (centre < 0 || centre >= LOGICAL_W || game->ground[centre] == 0) {
        return false;
    }
    for (int x = centre - GROUND_GAP / 2; x <= centre + GROUND_GAP / 2; x++) {
        if (x >= 0 && x < LOGICAL_W) {
            game->ground[x] = 0;
        }
    }
    return true;
}

/* Enemies that come down this far wipe the shield under them. */
static void crush_shields(Game *game)
{
    if (swarm_bottom(&game->swarm) <= SHIELD_Y) {
        return;
    }
    for (int row = 0; row < SWARM_ROWS; row++) {
        for (int col = 0; col < SWARM_COLS; col++) {
            SDL_Rect rect;
            if (!swarm_enemy_rect(&game->swarm, row, col, &rect)) {
                continue;
            }
            for (int i = 0; i < SHIELD_COUNT; i++) {
                shield_erase(&game->shields[i], &rect);
            }
        }
    }
}

static void resolve_hits(Game *game)
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet *bullet = &game->bullets.items[i];
        if (!bullet->active) {
            continue;
        }
        SDL_Rect rect = bullet_rect(bullet);
        if (hit_shields(game, &rect, bullet->vy > 0.0f)) {
            bullet->active = false;
        } else if (bullet->vy < 0.0f) {
            int points;
            if (swarm_hit(&game->swarm, &rect, &points)) {
                bullet->active = false;
                game->score += points;
            }
        } else if (player_overlaps(&game->player, &rect)) {
            player_hit(&game->player);
            bullets_clear(&game->bullets);
            return;
        } else if (hit_ground(game, &rect)) {
            bullet->active = false;
        }
    }
}

static void update_playing(Game *game, float dt)
{
    float x, y;
    int direction = (game->key_right ? 1 : 0) - (game->key_left ? 1 : 0);
    if (player_update(&game->player, dt, direction, game->key_fire)) {
        player_muzzle(&game->player, &x, &y);
        bullets_spawn(&game->bullets, x, y, -BULLET_SPEED);
    }
    if (player_is_down(&game->player)) {
        return; /* everything waits for the respawn */
    }
    if (swarm_update(&game->swarm, dt, &x, &y)) {
        bullets_spawn(&game->bullets, x, y, BOMB_SPEED);
    }
    bullets_update(&game->bullets, dt);
    resolve_hits(game);
    crush_shields(game);

    bool landed = swarm_bottom(&game->swarm) >= PLAYER_Y - PLAYER_GUN_H;
    if (game->player.lives == 0 || landed) {
        set_state(game, STATE_GAME_OVER);
    } else if (game->swarm.alive == 0) {
        game->wave++;
        swarm_init(&game->swarm, game->wave);
        bullets_clear(&game->bullets);
    }
}

void game_update(Game *game, float dt)
{
    switch (game->state) {
    case STATE_PLAYING:
        update_playing(game, dt);
        game->state_time += dt;
        break;
    case STATE_MENU:
    case STATE_GAME_OVER:
        game->state_time += dt;
        break;
    case STATE_QUIT:
        break;
    }
}

static bool render_playing(const Game *game, SDL_Renderer *renderer, Assets *assets)
{
    bool ok = SDL_SetRenderDrawColor(renderer, GROUND_COLOR, 255) == 0;
    for (int x = 0; x < LOGICAL_W; x++) {
        if (game->ground[x] != 0) {
            SDL_Rect cell = {x, GROUND_Y, 1, GROUND_H};
            ok = SDL_RenderFillRect(renderer, &cell) == 0 && ok;
        }
    }
    for (int i = 0; i < SHIELD_COUNT; i++) {
        ok = shield_render(&game->shields[i], renderer) && ok;
    }
    ok = swarm_render(&game->swarm, renderer) && ok;
    ok = bullets_render(&game->bullets, renderer) && ok;
    ok = player_render(&game->player, renderer) && ok;
    return ui_draw_hud(assets, renderer, game->score, game->player.lives, game->wave) && ok;
}

void game_render(const Game *game, SDL_Renderer *renderer, Assets *assets)
{
    int status = 0;
    switch (game->state) {
    case STATE_PLAYING:
        status = SDL_SetRenderDrawColor(renderer, PLAY_BG_R, PLAY_BG_G, PLAY_BG_B, 255);
        break;
    case STATE_MENU:
    case STATE_GAME_OVER:
    case STATE_QUIT:
        status = SDL_SetRenderDrawColor(renderer, MENU_BG_R, MENU_BG_G, MENU_BG_B, 255);
        break;
    }
    bool ok = status == 0 && SDL_RenderClear(renderer) == 0;
    if (game->state == STATE_PLAYING) {
        ok = render_playing(game, renderer, assets) && ok;
    } else if (game->state == STATE_MENU) {
        ok = ui_draw_menu(assets, renderer, game->state_time) && ok;
    } else if (game->state == STATE_GAME_OVER) {
        ok = ui_draw_game_over(assets, renderer, game->score) && ok;
    }
    if (!ok) {
        fprintf(stderr, "game_render: %s\n", SDL_GetError());
    }
}
