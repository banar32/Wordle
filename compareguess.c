#include <wchar.h>
#include <wctype.h>
#include "wordle.h"
#include "compareguess.h"

void compare_guess(wchar_t *guess_word, wchar_t *secret_word, LetterStatus curstatuses[WORD_LEN]){
    wchar_t cur_letter;
    int used_words[WORD_LEN] = {0};
    for (int i = 0; i < WORD_LEN;i++){
        if (guess_word[i] == secret_word[i]){
            curstatuses[i] = LETTER_CORRECT;
            used_words[i] = 1;
        }
        else {
            curstatuses[i] = LETTER_ABSENT;
        }
    }
    for (int i = 0; i < WORD_LEN;i++){
        if (curstatuses[i] == LETTER_CORRECT){
            continue;
        }
        int fl1 = 0;
        cur_letter = guess_word[i];
        for (int jk = 0;jk < WORD_LEN;jk++){
            if (used_words[jk] == 0){
                if (cur_letter == secret_word[jk]){
                    fl1++;
                    used_words[jk]=1;
                    break;
                }
            }
        }
        if (fl1 > 0){
            curstatuses[i] = LETTER_PRESENT;
        }   

    }
}
void update_keyboard(const wchar_t *guess_word, const LetterStatus curstatuses[WORD_LEN], LetterStatus keyboard_status[ALPHABET_SIZE]) {
    const wchar_t *alphabet = L"абвгдежзийклмнопрстуфхцчшщъыьэюяё";
    for (int i = 0; i < WORD_LEN; i++) {
        for (int j = 0; j < ALPHABET_SIZE; j++) {
            if (guess_word[i] == alphabet[j]) {
                if (curstatuses[i] > keyboard_status[j]) {
                    keyboard_status[j] = curstatuses[i];
                }
                break;
            }
        }
    }
}