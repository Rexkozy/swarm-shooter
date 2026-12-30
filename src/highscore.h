#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <stdbool.h>

#include "config.h"

typedef struct {
    char name[HIGHSCORE_NAME_SIZE];
    int score;
} HighScore;

typedef struct {
    HighScore entries[HIGHSCORE_MAX]; /* best first */
    int count;
} HighScores;

/* A missing or damaged file gives an empty or shorter table. */
void highscores_load(HighScores *scores, const char *path);
bool highscores_qualifies(const HighScores *scores, int value);
bool highscores_insert(HighScores *scores, const char *name, int value);
bool highscores_save(const HighScores *scores, const char *path);

#endif
