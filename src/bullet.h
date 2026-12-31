#ifndef BULLET_H
#define BULLET_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"
#include "config.h"

typedef struct {
    float x, y; /* top left */
    float vy;   /* px/s, negative is up */
    bool active;
} Bullet;

typedef struct {
    Bullet items[MAX_BULLETS];
} BulletPool;

void bullets_clear(BulletPool *pool);
/* Returns false when the pool is full. */
bool bullets_spawn(BulletPool *pool, float x, float y, float vy);
void bullets_update(BulletPool *pool, float dt);
SDL_Rect bullet_rect(const Bullet *bullet);
bool bullets_render(const BulletPool *pool, SDL_Renderer *renderer, const Assets *assets);

#endif
