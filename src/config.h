#ifndef CONFIG_H
#define CONFIG_H

#define WINDOW_TITLE "Swarm Shooter"

#define LOGICAL_W 248
#define LOGICAL_H 200
#define SCALE 4 /* window is 992x800 */

#define TICKS_PER_SECOND 60
#define TICK_SECONDS (1.0 / TICKS_PER_SECOND)
#define MAX_FRAME_SECONDS 0.1 /* cap after a stall */

/* The ship is hit on two boxes: wings (hull) and nose (gun). */
#define PLAYER_HULL_W 13
#define PLAYER_HULL_H 5
#define PLAYER_GUN_W 5
#define PLAYER_GUN_H 5
#define PLAYER_Y 174          /* top of the hull */
#define PLAYER_SPEED 110.0f   /* px/s */
#define PLAYER_COOLDOWN 0.4f  /* s between shots */
#define PLAYER_LIVES 3
#define PLAYER_RESPAWN 1.5f   /* s pause after a hit */
#define PLAYER_COLOR 90, 220, 255

#define MAX_BULLETS 16 /* shots and bombs together */
#define BULLET_W 2
#define BULLET_LEN 7
#define BULLET_SPEED 170.0f /* px/s */
#define BOMB_SPEED 90.0f /* px/s */
#define BOMB_MIN_GAP 0.6f /* s between bombs */
#define BOMB_MAX_GAP 1.4f

#define SWARM_ROWS 4
#define SWARM_COLS 10
#define ENEMY_BODY_W 11
#define ENEMY_BODY_H 10
#define SWARM_PITCH_X 17
#define SWARM_PITCH_Y 13
#define SWARM_START_X 20
#define SWARM_START_Y 30
#define SWARM_MARGIN 4       /* gap kept to the screen edge */
#define SWARM_SPEED 18.0f    /* px/s, full swarm, wave 1 */
#define SWARM_DROP 6         /* px down at each edge */
#define SWARM_RAGE 2.0f      /* extra speed factor when almost dead */
#define WAVE_SPEED_UP 0.15f  /* extra speed factor per wave */
#define WAVE_LOWER 6         /* px lower start per wave */
#define WAVE_LOWER_MAX 4     /* waves that start lower */
/* Enemy lives per row, top row first, for each difficulty. */
#define ROW_HP_EASY {1, 1, 1, 1}
#define ROW_HP_NORMAL {2, 1, 1, 1}
#define ROW_HP_HARD {3, 2, 2, 2}
#define SPEED_FACTORS {0.7f, 1.0f, 1.4f} /* slow, normal, fast */
#define MENU_ROWS 3 /* difficulty, speed, lives */
#define SETTING_DEFAULT 1 /* normal */
#define MIN_LIVES 1
#define MAX_LIVES 5
#define ROW_POINTS {40, 25, 15, 15}
/* Burst colours, matched to the sprites. */
#define ENEMY_TOP_COLOR 225, 130, 60
#define ENEMY_MID_COLOR 120, 205, 95
#define ENEMY_LOW_COLOR 80, 160, 235
#define ENEMY_BOB 0.7f       /* px the enemies float up and down */
#define ENEMY_BOB_SPEED 3.0f /* rad/s */
#define ARMOUR_1_COLOR 120, 220, 255 /* one extra hit left */
#define ARMOUR_2_COLOR 255, 215, 110 /* two extra hits left */
#define ARMOUR_ALPHA 190

#define BONUS_W 10
#define BONUS_BODY_H 10
#define BONUS_Y 15
#define BONUS_SPEED 70.0f   /* px/s */
#define BONUS_MIN_GAP 12.0f /* s between bonus ships */
#define BONUS_MAX_GAP 20.0f
#define BONUS_POINTS {60, 120, 180}
#define BONUS_COLOR 255, 240, 120

#define GROUND_Y 186
#define GROUND_H 1
#define GROUND_COLOR 110, 130, 170
#define GROUND_GAP 3 /* px a bomb cuts out */

#define SHIELD_COUNT 3
#define SHIELD_COLS 26 /* one cell is one pixel */
#define SHIELD_ROWS 9
#define SHIELD_BEVEL 3 /* cells cut off each corner */
#define SHIELD_FIRST_X 42
#define SHIELD_PITCH_X 69
#define SHIELD_Y 150
#define SHIELD_CELL_HP 2
#define SHIELD_SPLASH_HALF_W 3 /* cells each side of the hit */
#define SHIELD_SPLASH_DEPTH 6
#define SHIELD_SPLASH_CHANCE 65 /* % of outer cells damaged */
#define SHIELD_COLOR 70, 200, 180
#define SHIELD_WORN_COLOR 35, 105, 110

#define HIGHSCORE_MAX 10
#define HIGHSCORE_NAME_SIZE 8 /* 7 characters and the NUL */
#define HIGHSCORE_DEFAULT_NAME "PLAYER"
#define SCORE_FILE "highscores.txt"
#define SMOKE_SCORE_FILE "smoke_highscores.txt"

#define STAR_COUNT 70
#define STAR_MIN_SPEED 4.0f /* px/s */
#define STAR_MAX_SPEED 22.0f
#define BACKGROUND_TILE 64     /* px, one tile of the backdrop */
#define BACKGROUND_SPEED 5.0f  /* px/s */
#define MAX_PARTICLES 256
#define PARTICLE_LIFE 0.55f    /* s, longest */
#define PARTICLE_SIZE 1.2f     /* px, largest */
#define SPARK_COLOR 255, 255, 255
#define FLAME_COLOR 255, 170, 60
#define FLAME_SPEED 45.0f      /* px/s */
#define SHAKE_TIME 0.4f        /* s after the ship is hit */
#define SHAKE_SIZE 3.0f        /* px at the start */

#define SOUND_VOLUME 70      /* of 128 */
#define SOUND_QUIET_VOLUME 28 /* enemy bombs */

#define ART_DIR "assets/kenney/"  /* downloaded art and sounds */
#define KEY_DIR "assets/sprites/" /* own key pictures */
#define FONT_FILE "assets/PressStart2P-Regular.ttf"
#define FONT_SIZE 8 /* px, the font's native grid */
#define TEXT_COLOR 235, 235, 245
#define TITLE_COLOR 90, 220, 255
#define PROMPT_FADE 3.0f /* rad/s of the start prompt */

#endif
