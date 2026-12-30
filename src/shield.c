#include "shield.h"

#include <stdlib.h>

void shield_init(Shield *shield, int x, int y)
{
    shield->x = x;
    shield->y = y;
    for (int row = 0; row < SHIELD_ROWS; row++) {
        /* Distance to the nearer of top and bottom edge. */
        int edge = row < SHIELD_ROWS - 1 - row ? row : SHIELD_ROWS - 1 - row;
        int inset = edge < SHIELD_BEVEL ? SHIELD_BEVEL - edge : 0;
        for (int col = 0; col < SHIELD_COLS; col++) {
            bool inside = col >= inset && col < SHIELD_COLS - inset;
            shield->hp[row][col] = inside ? SHIELD_CELL_HP : 0;
        }
    }
}

/* Ragged damage around one cell, mostly ahead of the projectile. */
static void splash(Shield *shield, int row, int col, bool moving_down)
{
    int first_row = moving_down ? row - 1 : row - SHIELD_SPLASH_DEPTH + 2;
    for (int r = first_row; r < first_row + SHIELD_SPLASH_DEPTH; r++) {
        for (int c = col - SHIELD_SPLASH_HALF_W; c <= col + SHIELD_SPLASH_HALF_W; c++) {
            if (r < 0 || r >= SHIELD_ROWS || c < 0 || c >= SHIELD_COLS ||
                shield->hp[r][c] == 0) {
                continue;
            }
            bool core = abs(r - row) <= 1 && abs(c - col) <= 1;
            if (core || rand() % 100 < SHIELD_SPLASH_CHANCE) {
                shield->hp[r][c]--;
            }
        }
    }
}

bool shield_hit(Shield *shield, const SDL_Rect *projectile, bool moving_down)
{
    SDL_Rect area = {shield->x, shield->y, SHIELD_COLS, SHIELD_ROWS};
    SDL_Rect overlap;
    if (!SDL_IntersectRect(projectile, &area, &overlap)) {
        return false;
    }
    /* overlap lies inside area, so row and col are in range. */
    for (int i = 0; i < overlap.h; i++) {
        /* Scan in the direction of travel: nearest cell first. */
        int y = moving_down ? overlap.y + i : overlap.y + overlap.h - 1 - i;
        for (int x = overlap.x; x < overlap.x + overlap.w; x++) {
            int row = y - shield->y;
            int col = x - shield->x;
            if (shield->hp[row][col] > 0) {
                splash(shield, row, col, moving_down);
                return true;
            }
        }
    }
    return false;
}

void shield_erase(Shield *shield, const SDL_Rect *area)
{
    SDL_Rect whole = {shield->x, shield->y, SHIELD_COLS, SHIELD_ROWS};
    SDL_Rect overlap;
    if (!SDL_IntersectRect(area, &whole, &overlap)) {
        return;
    }
    for (int y = overlap.y; y < overlap.y + overlap.h; y++) {
        for (int x = overlap.x; x < overlap.x + overlap.w; x++) {
            shield->hp[y - shield->y][x - shield->x] = 0;
        }
    }
}

static bool render_cells(const Shield *shield, SDL_Renderer *renderer, bool worn)
{
    bool ok = true;
    for (int row = 0; row < SHIELD_ROWS; row++) {
        for (int col = 0; col < SHIELD_COLS; col++) {
            int hp = shield->hp[row][col];
            if (hp > 0 && (hp < SHIELD_CELL_HP) == worn) {
                ok = SDL_RenderDrawPoint(renderer, shield->x + col, shield->y + row) == 0 && ok;
            }
        }
    }
    return ok;
}

bool shield_render(const Shield *shield, SDL_Renderer *renderer)
{
    bool ok = SDL_SetRenderDrawColor(renderer, SHIELD_COLOR, 255) == 0 &&
              render_cells(shield, renderer, false);
    return SDL_SetRenderDrawColor(renderer, SHIELD_WORN_COLOR, 255) == 0 &&
           render_cells(shield, renderer, true) && ok;
}
