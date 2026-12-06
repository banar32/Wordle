#ifndef KEYBOARD_H
#define KEYBOARD_H
#include <wchar.h>
#include "wordle.h"
void draw_keyboard(const LetterStatus keyboard_status[ALPHABET_SIZE]);
void draw_guesses(const wchar_t guesses[MAX_ATTEMPTS][WORD_LEN + 1], const LetterStatus results[MAX_ATTEMPTS][WORD_LEN]);
#endif