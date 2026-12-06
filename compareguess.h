#ifndef COMPAREGUESS_H
#define COMPAREGUESS_H

#include <wchar.h>
#include "wordle.h"

void compare_guess(wchar_t *guess_word, wchar_t *secret_word, LetterStatus curstatuses[WORD_LEN]);
void update_keyboard(const wchar_t *guess_word, const LetterStatus curstatuses[WORD_LEN], LetterStatus keyboard_status[ALPHABET_SIZE]);


#endif