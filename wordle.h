#ifndef WORDLE_H
#define WORDLE_H

#define WORD_LEN 5
#define MAX_ATTEMPTS 6
#define ALPHABET_SIZE 33

typedef enum {
    LETTER_UNKNOWN = -1,
    LETTER_ABSENT = 0,
    LETTER_PRESENT = 1,
    LETTER_CORRECT = 2
} LetterStatus;

typedef struct {
    int games_played;
    int wins;
    int current_streak;
    int max_streak;
} PlayerStats;

#endif