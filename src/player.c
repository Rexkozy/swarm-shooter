#include "player.h"

#include "config.h"

void player_init(Player *player, int lives)
{
    player->x = (LOGICAL_W - PLAYER_HULL_W) / 2.0f;
    player->cooldown = 0.0f;
    player->lives = lives;
    player->respawn = 0.0f;
}

void player_hit(Player *player)
{
    if (player->lives > 0) {
        player->lives--;
    }
    player->respawn = PLAYER_RESPAWN;
    player->cooldown = 0.0f;
}

bool player_is_down(const Player *player)
{
    return player->respawn > 0.0f;
}

bool player_update(Player *player, float dt, int direction, bool fire)
{
    if (player_is_down(player)) {
        player->respawn -= dt;
        return false;
    }
    player->x += (float)direction * PLAYER_SPEED * dt;
    if (player->x < 0.0f) {
        player->x = 0.0f;
    } else if (player->x > LOGICAL_W - PLAYER_HULL_W) {
        player->x = LOGICAL_W - PLAYER_HULL_W;
    }

    if (player->cooldown > 0.0f) {
        player->cooldown -= dt;
    }
    if (fire && player->cooldown <= 0.0f) {
        player->cooldown = PLAYER_COOLDOWN;
        return true;
    }
    return false;
}

static int hull_x(const Player *player)
{
    return (int)(player->x + 0.5f);
}

void player_muzzle(const Player *player, float *x, float *y)
{
    *x = (float)(hull_x(player) + (PLAYER_HULL_W - BULLET_W) / 2);
    *y = (float)(PLAYER_Y - PLAYER_GUN_H - BULLET_LEN);
}

static SDL_Rect hull_rect(const Player *player)
{
    SDL_Rect rect = {hull_x(player), PLAYER_Y, PLAYER_HULL_W, PLAYER_HULL_H};
    return rect;
}

static SDL_Rect gun_rect(const Player *player)
{
    SDL_Rect rect = {hull_x(player) + (PLAYER_HULL_W - PLAYER_GUN_W) / 2,
                     PLAYER_Y - PLAYER_GUN_H, PLAYER_GUN_W, PLAYER_GUN_H};
    return rect;
}

bool player_overlaps(const Player *player, const SDL_Rect *rect)
{
    SDL_Rect hull = hull_rect(player);
    SDL_Rect gun = gun_rect(player);
    return SDL_HasIntersection(rect, &hull) || SDL_HasIntersection(rect, &gun);
}

bool player_render(const Player *player, SDL_Renderer *renderer, const Assets *assets)
{
    SDL_Color color = {PLAYER_COLOR, 255};
    int x = hull_x(player);
    if (!player_is_down(player)) {
        return assets_draw(assets, renderer, SPRITE_PLAYER, x, PLAYER_Y - PLAYER_GUN_H, color);
    }
    if (player->respawn > PLAYER_RESPAWN - PLAYER_BOOM_TIME) {
        return assets_draw(assets, renderer, SPRITE_EXPLOSION, x + 1, PLAYER_Y - 2, color);
    }
    return true;
}
