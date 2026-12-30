#include "bullet.h"

void bullets_clear(BulletPool *pool)
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        pool->items[i].active = false;
    }
}

bool bullets_spawn(BulletPool *pool, float x, float y, float vy)
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet *bullet = &pool->items[i];
        if (!bullet->active) {
            bullet->x = x;
            bullet->y = y;
            bullet->vy = vy;
            bullet->active = true;
            return true;
        }
    }
    return false;
}

void bullets_update(BulletPool *pool, float dt)
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet *bullet = &pool->items[i];
        if (!bullet->active) {
            continue;
        }
        bullet->y += bullet->vy * dt;
        if (bullet->y + BULLET_LEN < 0.0f || bullet->y > LOGICAL_H) {
            bullet->active = false;
        }
    }
}

SDL_Rect bullet_rect(const Bullet *bullet)
{
    SDL_Rect rect = {(int)bullet->x, (int)bullet->y, BULLET_W, BULLET_LEN};
    return rect;
}

bool bullets_render(const BulletPool *pool, SDL_Renderer *renderer)
{
    bool ok = true;
    for (int i = 0; i < MAX_BULLETS; i++) {
        const Bullet *bullet = &pool->items[i];
        if (!bullet->active) {
            continue;
        }
        SDL_Rect rect = bullet_rect(bullet);
        int status = bullet->vy < 0.0f
                         ? SDL_SetRenderDrawColor(renderer, BULLET_COLOR, 255)
                         : SDL_SetRenderDrawColor(renderer, BOMB_COLOR, 255);
        ok = status == 0 && SDL_RenderFillRect(renderer, &rect) == 0 && ok;
    }
    return ok;
}
