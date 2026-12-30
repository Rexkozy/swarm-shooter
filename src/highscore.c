#include "highscore.h"

#include <stdio.h>

void highscores_load(HighScores *scores, const char *path)
{
    *scores = (HighScores){0};
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return; /* normal on the first run */
    }
    char line[64];
    while (fgets(line, sizeof line, file) != NULL) {
        long value;
        char name[HIGHSCORE_NAME_SIZE];
        /* %7s must stay HIGHSCORE_NAME_SIZE - 1. */
        if (sscanf(line, "%9ld%*1[ ]%7s", &value, name) == 2 && value > 0) {
            highscores_insert(scores, name, (int)value);
        }
    }
    fclose(file);
}

bool highscores_qualifies(const HighScores *scores, int value)
{
    if (value <= 0) {
        return false;
    }
    return scores->count < HIGHSCORE_MAX ||
           value > scores->entries[HIGHSCORE_MAX - 1].score;
}

bool highscores_insert(HighScores *scores, const char *name, int value)
{
    int pos = scores->count;
    while (pos > 0 && scores->entries[pos - 1].score < value) {
        pos--;
    }
    if (value <= 0 || pos >= HIGHSCORE_MAX) {
        return false;
    }
    if (scores->count < HIGHSCORE_MAX) {
        scores->count++;
    }
    for (int i = scores->count - 1; i > pos; i--) {
        scores->entries[i] = scores->entries[i - 1];
    }
    scores->entries[pos].score = value;
    snprintf(scores->entries[pos].name, sizeof scores->entries[pos].name, "%s", name);
    return true;
}

bool highscores_save(const HighScores *scores, const char *path)
{
    /* Write a temporary file first: a failure keeps the old scores. */
    char temporary[1100];
    int n = snprintf(temporary, sizeof temporary, "%s.tmp", path);
    if (n < 0 || (size_t)n >= sizeof temporary) {
        return false;
    }
    FILE *file = fopen(temporary, "w");
    if (file == NULL) {
        perror(temporary);
        return false;
    }
    bool ok = true;
    for (int i = 0; i < scores->count; i++) {
        ok = fprintf(file, "%d %s\n", scores->entries[i].score, scores->entries[i].name) > 0 &&
             ok;
    }
    ok = fclose(file) == 0 && ok; /* a full disk can show up only here */
    if (!ok || rename(temporary, path) != 0) {
        perror(path);
        remove(temporary);
        return false;
    }
    return true;
}
