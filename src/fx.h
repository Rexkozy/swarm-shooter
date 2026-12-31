#ifndef FX_H
#define FX_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"
#include "config.h"

typedef struct {
    float x, y;
    float speed; /* px/s downwards */
    float size;  /* px */
    Uint8 level; /* brightness */
} Star;

typedef struct {
    float x, y;
    float vx, vy; /* px/s */
    float life;   /* s left, 0 is a free slot */
    float start;  /* life it began with */
    float size;   /* px */
    Uint8 r, g, b;
} Particle;

/* Decoration only: nothing here affects the game rules. */
typedef struct {
    Star stars[STAR_COUNT];
    Particle particles[MAX_PARTICLES];
    float scroll; /* px the backdrop has moved */
    float shake;  /* s left of the screen shake */
} Effects;

void fx_init(Effects *fx);
void fx_update(Effects *fx, float dt);
/* count particles flying apart from x, y at up to speed px/s. */
void fx_burst(Effects *fx, float x, float y, int count, float speed, SDL_Color color);
void fx_flame(Effects *fx, float x, float y);
void fx_shake(Effects *fx);
/* How far to move the picture this frame, in whole px. */
void fx_shake_offset(const Effects *fx, int *dx, int *dy);
bool fx_render_background(const Effects *fx, SDL_Renderer *renderer, const Assets *assets);
bool fx_render_particles(const Effects *fx, SDL_Renderer *renderer);

#endif
