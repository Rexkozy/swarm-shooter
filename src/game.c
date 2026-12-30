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

static void new_swarm(Game *game)
{
    static const int row_hp[3][SWARM_ROWS] = {ROW_HP_EASY, ROW_HP_NORMAL, ROW_HP_HARD};
    static const float factors[3] = SPEED_FACTORS;
    swarm_init(&game->swarm, game->wave, row_hp[game->difficulty],
               SWARM_SPEED * factors[game->speed]);
}

static void start_game(Game *game)
{
    release_keys(game);
    /* One life in smoke mode, so game over is reached. */
    player_init(&game->player, game->smoke ? 1 : game->start_lives);
    bullets_clear(&game->bullets);
    game->score = 0;
    game->wave = 1;
    new_swarm(game);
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
    game->menu_row = 0;
    game->difficulty = SETTING_DEFAULT;
    game->speed = SETTING_DEFAULT;
    game->start_lives = PLAYER_LIVES;
    /* Smoke runs must not touch the real scores. */
    const char *file = smoke ? SMOKE_SCORE_FILE : SCORE_FILE;
    if (!assets_path(game->score_path, sizeof game->score_path, file)) {
        fprintf(stderr, "path too long: %s\n", file);
        return false;
    }
    highscores_load(&game->scores, game->score_path);
    set_state(game, STATE_MENU);
    return true;
}

static int clamp(int value, int low, int high)
{
    return value < low ? low : value > high ? high : value;
}

static void menu_key(Game *game, SDL_Scancode key)
{
    int change = (key == SDL_SCANCODE_RIGHT ? 1 : 0) - (key == SDL_SCANCODE_LEFT ? 1 : 0);
    if (key == SDL_SCANCODE_SPACE) {
        start_game(game);
    } else if (key == SDL_SCANCODE_ESCAPE) {
        set_state(game, STATE_QUIT);
    } else if (key == SDL_SCANCODE_UP) {
        game->menu_row = (game->menu_row + MENU_ROWS - 1) % MENU_ROWS;
    } else if (key == SDL_SCANCODE_DOWN) {
        game->menu_row = (game->menu_row + 1) % MENU_ROWS;
    } else if (game->menu_row == 0) {
        game->difficulty = clamp(game->difficulty + change, 0, 2);
    } else if (game->menu_row == 1) {
        game->speed = clamp(game->speed + change, 0, 2);
    } else {
        game->start_lives = clamp(game->start_lives + change, MIN_LIVES, MAX_LIVES);
    }
}

static void save_score(Game *game)
{
    const char *name = game->name[0] != '\0' ? game->name : HIGHSCORE_DEFAULT_NAME;
    highscores_insert(&game->scores, name, game->score);
    highscores_save(&game->scores, game->score_path);
}

/* Name entry: letters and digits only, so the file stays simple. */
static void name_key(Game *game, SDL_Scancode key)
{
    size_t length = strlen(game->name);
    char typed = '\0';
    if (key >= SDL_SCANCODE_A && key <= SDL_SCANCODE_Z) {
        typed = (char)('A' + (key - SDL_SCANCODE_A));
    } else if (key >= SDL_SCANCODE_1 && key <= SDL_SCANCODE_9) {
        typed = (char)('1' + (key - SDL_SCANCODE_1));
    } else if (key == SDL_SCANCODE_0) {
        typed = '0';
    }

    if (typed != '\0' && length + 1 < sizeof game->name) {
        game->name[length] = typed;
        game->name[length + 1] = '\0';
    } else if (key == SDL_SCANCODE_BACKSPACE && length > 0) {
        game->name[length - 1] = '\0';
    } else if (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER) {
        save_score(game);
        set_state(game, STATE_MENU);
    } else if (key == SDL_SCANCODE_ESCAPE) {
        set_state(game, STATE_MENU); /* leaves without saving */
    }
}

static void end_game(Game *game)
{
    game->entering_name = highscores_qualifies(&game->scores, game->score);
    game->name[0] = '\0';
    set_state(game, STATE_GAME_OVER);
}

void game_destroy(Game *game)
{
    game->state = STATE_QUIT;
}

static void handle_key_down(Game *game, SDL_Scancode key)
{
    switch (game->state) {
    case STATE_MENU:
        menu_key(game, key);
        break;
    case STATE_PLAYING:
        if (key == SDL_SCANCODE_ESCAPE) {
            set_state(game, STATE_MENU);
        } else {
            set_held_key(game, key, true);
        }
        break;
    case STATE_GAME_OVER:
        if (game->entering_name) {
            name_key(game, key);
        } else if (key == SDL_SCANCODE_SPACE || key == SDL_SCANCODE_ESCAPE) {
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
        end_game(game);
    } else if (game->swarm.alive == 0) {
        game->wave++;
        new_swarm(game);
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
    ok = swarm_render(&game->swarm, renderer, assets) && ok;
    ok = bullets_render(&game->bullets, renderer) && ok;
    ok = player_render(&game->player, renderer, assets) && ok;
    return ui_draw_hud(assets, renderer, game->score, game->player.lives, game->wave) && ok;
}

static bool render_menu(const Game *game, SDL_Renderer *renderer, Assets *assets)
{
    static const char *const levels[3] = {"EASY", "NORMAL", "HARD"};
    static const char *const speeds[3] = {"SLOW", "NORMAL", "FAST"};
    char lives[8];
    snprintf(lives, sizeof lives, "%d", game->start_lives);
    MenuView view = {game->menu_row,
                     {levels[game->difficulty], speeds[game->speed], lives},
                     game->state_time};
    return ui_draw_menu(assets, renderer, &view, &game->scores);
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
        ok = render_menu(game, renderer, assets) && ok;
    } else if (game->state == STATE_GAME_OVER) {
        const char *name = game->entering_name ? game->name : NULL;
        ok = ui_draw_game_over(assets, renderer, game->score, name) && ok;
    }
    if (!ok) {
        fprintf(stderr, "game_render: %s\n", SDL_GetError());
    }
}
