#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "assets.h"
#include "bullet.h"
#include "enemy.h"
#include "fx.h"
#include "highscore.h"
#include "player.h"
#include "shield.h"

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_GAME_OVER,
    STATE_QUIT
} GameState;

typedef struct {
    GameState state;
    float state_time; /* seconds in this state */
    bool smoke;       /* --smoke run */
    /* Held keys, tracked from events so smoke mode works. */
    bool key_left, key_right, key_fire;
    Player player;
    BulletPool bullets; /* vy < 0: player shot, vy > 0: bomb */
    Swarm swarm;
    Shield shields[SHIELD_COUNT];
    Uint8 ground[LOGICAL_W]; /* 1 intact, 0 gap, one per pixel */
    int score;
    int wave;
    /* Menu settings: 0 to 2, see SPEED_FACTORS and ROW_HP_*. */
    int menu_row;
    int difficulty;
    int speed;
    int start_lives;
    HighScores scores;
    char score_path[1024];
    Effects fx;
    unsigned sounds; /* bit per SoundId to start; main clears it */
    bool entering_name; /* game over, score reached the table */
    char name[HIGHSCORE_NAME_SIZE];
} Game;

bool game_init(Game *game, bool smoke);
void game_destroy(Game *game);

void game_handle_event(Game *game, const SDL_Event *event);
void game_update(Game *game, float dt);
void game_render(const Game *game, SDL_Renderer *renderer, Assets *assets);

#endif
