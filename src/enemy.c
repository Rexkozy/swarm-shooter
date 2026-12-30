#include "enemy.h"

#include <stdlib.h>

static float random_between(float low, float high)
{
    return low + (high - low) * ((float)rand() / (float)RAND_MAX);
}

static SDL_Rect enemy_rect(const Swarm *swarm, int row, int col)
{
    SDL_Rect rect = {(int)swarm->x + col * SWARM_PITCH_X,
                     (int)swarm->y + row * SWARM_PITCH_Y, ENEMY_BODY_W, ENEMY_BODY_H};
    return rect;
}

static SDL_Rect bonus_rect(const Swarm *swarm)
{
    SDL_Rect rect = {(int)swarm->bonus_x, BONUS_Y, BONUS_W, BONUS_BODY_H};
    return rect;
}

void swarm_init(Swarm *swarm, int wave, const int row_hp[SWARM_ROWS], float speed)
{
    int lower = wave - 1 < WAVE_LOWER_MAX ? wave - 1 : WAVE_LOWER_MAX;

    swarm->x = SWARM_START_X;
    swarm->y = (float)(SWARM_START_Y + lower * WAVE_LOWER);
    swarm->direction = 1;
    swarm->speed = speed * (1.0f + WAVE_SPEED_UP * (float)(wave - 1));
    for (int row = 0; row < SWARM_ROWS; row++) {
        for (int col = 0; col < SWARM_COLS; col++) {
            swarm->hp[row][col] = row_hp[row];
            swarm->boom[row][col] = 0.0f;
        }
    }
    swarm->alive = SWARM_ROWS * SWARM_COLS;
    swarm->frame = 0;
    swarm->frame_timer = SWARM_FRAME_TIME;
    swarm->bomb_timer = random_between(BOMB_MIN_GAP, BOMB_MAX_GAP);
    swarm->bonus_active = false;
    swarm->bonus_timer = random_between(BONUS_MIN_GAP, BONUS_MAX_GAP);
}

static bool column_alive(const Swarm *swarm, int col)
{
    for (int row = 0; row < SWARM_ROWS; row++) {
        if (swarm->hp[row][col] > 0) {
            return true;
        }
    }
    return false;
}

static void move_swarm(Swarm *swarm, float dt)
{
    int first = 0;
    int last = SWARM_COLS - 1;
    while (first < last && !column_alive(swarm, first)) {
        first++;
    }
    while (last > first && !column_alive(swarm, last)) {
        last--;
    }

    int total = SWARM_ROWS * SWARM_COLS;
    float dead = (float)(total - swarm->alive) / (float)total;
    float speed = swarm->speed * (1.0f + SWARM_RAGE * dead);
    float x = swarm->x + (float)swarm->direction * speed * dt;
    /* Only live columns count, so a thin swarm walks further. */
    float left = x + (float)(first * SWARM_PITCH_X);
    float right = x + (float)(last * SWARM_PITCH_X + ENEMY_BODY_W);
    if (left < SWARM_MARGIN || right > LOGICAL_W - SWARM_MARGIN) {
        swarm->direction = -swarm->direction;
        swarm->y += SWARM_DROP;
    } else {
        swarm->x = x;
    }
}

static void move_bonus(Swarm *swarm, float dt)
{
    if (swarm->bonus_active) {
        swarm->bonus_x += (float)swarm->bonus_direction * BONUS_SPEED * dt;
        if (swarm->bonus_x < -BONUS_W || swarm->bonus_x > LOGICAL_W) {
            swarm->bonus_active = false;
        }
        return;
    }
    swarm->bonus_timer -= dt;
    if (swarm->bonus_timer <= 0.0f) {
        swarm->bonus_active = true;
        swarm->bonus_direction = rand() % 2 == 0 ? 1 : -1;
        swarm->bonus_x = swarm->bonus_direction > 0 ? -BONUS_W : LOGICAL_W;
        swarm->bonus_timer = random_between(BONUS_MIN_GAP, BONUS_MAX_GAP);
    }
}

/* The lowest enemy of a random live column drops the bomb. */
static void pick_bomber(const Swarm *swarm, float *x, float *y)
{
    int col = rand() % SWARM_COLS;
    while (!column_alive(swarm, col)) {
        col = (col + 1) % SWARM_COLS;
    }
    int row = SWARM_ROWS - 1;
    while (swarm->hp[row][col] <= 0) {
        row--;
    }
    SDL_Rect rect = enemy_rect(swarm, row, col);
    *x = (float)(rect.x + (ENEMY_BODY_W - BULLET_W) / 2);
    *y = (float)(rect.y + ENEMY_BODY_H);
}

static void animate(Swarm *swarm, float dt)
{
    swarm->frame_timer -= dt;
    if (swarm->frame_timer <= 0.0f) {
        swarm->frame_timer = SWARM_FRAME_TIME;
        swarm->frame ^= 1;
    }
    for (int row = 0; row < SWARM_ROWS; row++) {
        for (int col = 0; col < SWARM_COLS; col++) {
            if (swarm->boom[row][col] > 0.0f) {
                swarm->boom[row][col] -= dt;
            }
        }
    }
}

bool swarm_update(Swarm *swarm, float dt, float *x, float *y)
{
    move_bonus(swarm, dt);
    animate(swarm, dt);
    if (swarm->alive == 0) {
        return false;
    }
    move_swarm(swarm, dt);

    swarm->bomb_timer -= dt;
    if (swarm->bomb_timer > 0.0f) {
        return false;
    }
    swarm->bomb_timer = random_between(BOMB_MIN_GAP, BOMB_MAX_GAP);
    pick_bomber(swarm, x, y);
    return true;
}

bool swarm_hit(Swarm *swarm, const SDL_Rect *shot, int *points)
{
    static const int row_points[SWARM_ROWS] = ROW_POINTS;
    static const int bonus_points[] = BONUS_POINTS;

    *points = 0;
    if (swarm->bonus_active) {
        SDL_Rect rect = bonus_rect(swarm);
        if (SDL_HasIntersection(shot, &rect)) {
            int count = (int)(sizeof bonus_points / sizeof bonus_points[0]);
            *points = bonus_points[rand() % count];
            swarm->bonus_active = false;
            return true;
        }
    }
    for (int row = 0; row < SWARM_ROWS; row++) {
        for (int col = 0; col < SWARM_COLS; col++) {
            if (swarm->hp[row][col] <= 0) {
                continue;
            }
            SDL_Rect rect = enemy_rect(swarm, row, col);
            if (!SDL_HasIntersection(shot, &rect)) {
                continue;
            }
            swarm->hp[row][col]--;
            if (swarm->hp[row][col] == 0) {
                swarm->alive--;
                swarm->boom[row][col] = EXPLOSION_TIME;
                *points = row_points[row];
            }
            return true;
        }
    }
    return false;
}

bool swarm_enemy_rect(const Swarm *swarm, int row, int col, SDL_Rect *rect)
{
    if (swarm->hp[row][col] <= 0) {
        return false;
    }
    *rect = enemy_rect(swarm, row, col);
    return true;
}

int swarm_bottom(const Swarm *swarm)
{
    for (int row = SWARM_ROWS - 1; row >= 0; row--) {
        for (int col = 0; col < SWARM_COLS; col++) {
            if (swarm->hp[row][col] > 0) {
                SDL_Rect rect = enemy_rect(swarm, row, col);
                return rect.y + rect.h;
            }
        }
    }
    return 0;
}

bool swarm_render(const Swarm *swarm, SDL_Renderer *renderer, const Assets *assets)
{
    /* Rows 2 and below share the last kind. */
    static const SDL_Color colors[3] = {
        {ENEMY_TOP_COLOR, 255}, {ENEMY_MID_COLOR, 255}, {ENEMY_LOW_COLOR, 255}};
    static const SpriteId sprites[3] = {SPRITE_TOP_0, SPRITE_MID_0, SPRITE_LOW_0};

    bool ok = true;
    for (int row = 0; row < SWARM_ROWS; row++) {
        int kind = row < 2 ? row : 2;
        for (int col = 0; col < SWARM_COLS; col++) {
            SDL_Rect rect = enemy_rect(swarm, row, col);
            if (swarm->hp[row][col] > 0) {
                ok = assets_draw(assets, renderer, sprites[kind] + swarm->frame, rect.x, rect.y,
                                 colors[kind]) && ok;
            } else if (swarm->boom[row][col] > 0.0f) {
                ok = assets_draw(assets, renderer, SPRITE_EXPLOSION, rect.x, rect.y,
                                 colors[kind]) && ok;
            }
        }
    }
    /* White core: more hits needed. A big core means two more. */
    ok = SDL_SetRenderDrawColor(renderer, ENEMY_ARMOUR_COLOR, 255) == 0 && ok;
    for (int row = 0; row < SWARM_ROWS; row++) {
        for (int col = 0; col < SWARM_COLS; col++) {
            if (swarm->hp[row][col] > 1) {
                SDL_Rect rect = enemy_rect(swarm, row, col);
                int inset = swarm->hp[row][col] > 2 ? 1 : 2;
                SDL_Rect core = {rect.x + inset + 1, rect.y + inset, rect.w - 2 * inset - 2,
                                 rect.h - 2 * inset};
                ok = SDL_RenderFillRect(renderer, &core) == 0 && ok;
            }
        }
    }
    if (swarm->bonus_active) {
        SDL_Rect rect = bonus_rect(swarm);
        SDL_Color color = {BONUS_COLOR, 255};
        ok = assets_draw(assets, renderer, SPRITE_BONUS, rect.x, rect.y, color) && ok;
    }
    return ok;
}
