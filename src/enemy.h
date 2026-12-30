#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"
#include "config.h"

typedef struct {
    float x, y;    /* top left of the formation */
    int direction; /* -1 left, 1 right */
    float speed;   /* px/s while the swarm is full */
    int hp[SWARM_ROWS][SWARM_COLS];
    int alive;
    float boom[SWARM_ROWS][SWARM_COLS]; /* s left of each burst */
    int frame;         /* 0 or 1 */
    float frame_timer; /* s until the frame flips */
    float bomb_timer; /* s until the next bomb */
    bool bonus_active;
    float bonus_x;
    int bonus_direction;
    float bonus_timer; /* s until the next bonus ship */
} Swarm;

/* speed is px/s for a full swarm in wave 1. */
void swarm_init(Swarm *swarm, int wave, const int row_hp[SWARM_ROWS], float speed);
/* Returns true when a bomb drops; its position is in x and y. */
bool swarm_update(Swarm *swarm, float dt, float *x, float *y);
/* Returns true when the shot hit something. points is 0 unless it died. */
bool swarm_hit(Swarm *swarm, const SDL_Rect *shot, int *points);
/* Lowest pixel row of a live enemy, 0 for an empty swarm. */
int swarm_bottom(const Swarm *swarm);
/* Returns false for a dead enemy. */
bool swarm_enemy_rect(const Swarm *swarm, int row, int col, SDL_Rect *rect);
bool swarm_render(const Swarm *swarm, SDL_Renderer *renderer, const Assets *assets);

#endif
