#include "fx.h"

#include <math.h>
#include <stdlib.h>

static float random_between(float low, float high)
{
    return low + (high - low) * ((float)rand() / (float)RAND_MAX);
}

void fx_init(Effects *fx)
{
    *fx = (Effects){0};
    for (int i = 0; i < STAR_COUNT; i++) {
        Star *star = &fx->stars[i];
        star->x = random_between(0.0f, LOGICAL_W);
        star->y = random_between(0.0f, LOGICAL_H);
        star->speed = random_between(STAR_MIN_SPEED, STAR_MAX_SPEED);
        /* Fast stars look near: bigger and brighter. */
        float near = (star->speed - STAR_MIN_SPEED) / (STAR_MAX_SPEED - STAR_MIN_SPEED);
        star->size = 0.25f + 0.5f * near;
        star->level = (Uint8)(90.0f + 150.0f * near);
    }
}

void fx_update(Effects *fx, float dt)
{
    fx->scroll = fmodf(fx->scroll + BACKGROUND_SPEED * dt, BACKGROUND_TILE);
    if (fx->shake > 0.0f) {
        fx->shake -= dt;
    }
    for (int i = 0; i < STAR_COUNT; i++) {
        Star *star = &fx->stars[i];
        star->y += star->speed * dt;
        if (star->y > LOGICAL_H) {
            star->y = 0.0f;
            star->x = random_between(0.0f, LOGICAL_W);
        }
    }
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *particle = &fx->particles[i];
        if (particle->life > 0.0f) {
            particle->life -= dt;
            particle->x += particle->vx * dt;
            particle->y += particle->vy * dt;
        }
    }
}

/* A full pool drops the new particle: it is only decoration. */
static Particle *free_particle(Effects *fx)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (fx->particles[i].life <= 0.0f) {
            return &fx->particles[i];
        }
    }
    return NULL;
}

void fx_burst(Effects *fx, float x, float y, int count, float speed, SDL_Color color)
{
    for (int i = 0; i < count; i++) {
        Particle *particle = free_particle(fx);
        if (particle == NULL) {
            return;
        }
        float angle = random_between(0.0f, 6.2832f);
        float pace = random_between(0.2f, 1.0f) * speed;
        particle->x = x;
        particle->y = y;
        particle->vx = cosf(angle) * pace;
        particle->vy = sinf(angle) * pace;
        particle->life = random_between(0.4f, 1.0f) * PARTICLE_LIFE;
        particle->start = particle->life;
        particle->size = random_between(0.4f, 1.0f) * PARTICLE_SIZE;
        particle->r = color.r;
        particle->g = color.g;
        particle->b = color.b;
    }
}

void fx_flame(Effects *fx, float x, float y)
{
    Particle *particle = free_particle(fx);
    if (particle == NULL) {
        return;
    }
    particle->x = x + random_between(-0.6f, 0.6f);
    particle->y = y;
    particle->vx = random_between(-4.0f, 4.0f);
    particle->vy = random_between(0.6f, 1.0f) * FLAME_SPEED;
    particle->life = random_between(0.08f, 0.16f);
    particle->start = particle->life;
    particle->size = random_between(0.6f, 1.0f) * PARTICLE_SIZE;
    particle->r = (Uint8[]){FLAME_COLOR}[0];
    particle->g = (Uint8[]){FLAME_COLOR}[1];
    particle->b = (Uint8[]){FLAME_COLOR}[2];
}

void fx_shake(Effects *fx)
{
    fx->shake = SHAKE_TIME;
}

void fx_shake_offset(const Effects *fx, int *dx, int *dy)
{
    *dx = 0;
    *dy = 0;
    if (fx->shake > 0.0f) {
        /* Two different rhythms, fading out with the time left. */
        float size = SHAKE_SIZE * fx->shake / SHAKE_TIME;
        *dx = (int)lroundf(sinf(fx->shake * 90.0f) * size);
        *dy = (int)lroundf(cosf(fx->shake * 70.0f) * size);
    }
}

bool fx_render_background(const Effects *fx, SDL_Renderer *renderer, const Assets *assets)
{
    SDL_Color white = {255, 255, 255, 255};
    bool ok = true;
    /* Whole screen pixels, so no seams show between tiles. */
    float offset = floorf(fx->scroll * SCALE) / SCALE - BACKGROUND_TILE;
    for (float y = offset; y < LOGICAL_H; y += BACKGROUND_TILE) {
        for (float x = 0.0f; x < LOGICAL_W; x += BACKGROUND_TILE) {
            SDL_FRect box = {x, y, BACKGROUND_TILE, BACKGROUND_TILE};
            ok = assets_draw_box(assets, renderer, SPRITE_BACKGROUND, &box, white) && ok;
        }
    }
    for (int i = 0; i < STAR_COUNT; i++) {
        const Star *star = &fx->stars[i];
        SDL_FRect dot = {star->x, star->y, star->size, star->size};
        ok = SDL_SetRenderDrawColor(renderer, 255, 255, 255, star->level) == 0 &&
             SDL_RenderFillRectF(renderer, &dot) == 0 && ok;
    }
    return ok;
}

bool fx_render_particles(const Effects *fx, SDL_Renderer *renderer)
{
    bool ok = true;
    for (int i = 0; i < MAX_PARTICLES; i++) {
        const Particle *particle = &fx->particles[i];
        if (particle->life <= 0.0f) {
            continue;
        }
        /* Fades out and shrinks as its life runs down. */
        float left = particle->life / particle->start;
        float size = particle->size * (0.4f + 0.6f * left);
        SDL_FRect dot = {particle->x - size / 2.0f, particle->y - size / 2.0f, size, size};
        ok = SDL_SetRenderDrawColor(renderer, particle->r, particle->g, particle->b,
                                    (Uint8)(255.0f * left)) == 0 &&
             SDL_RenderFillRectF(renderer, &dot) == 0 && ok;
    }
    return ok;
}
