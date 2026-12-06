#include <wchar.h>
#include "keyboard.h"

void draw_guesses(const wchar_t guesses[MAX_ATTEMPTS][WORD_LEN + 1], const LetterStatus results[MAX_ATTEMPTS][WORD_LEN]){
    wprintf(L"\033[2J\033[H");
    wprintf(L"         \033[1;36mПОПЫТКИ\033[0m\n");
    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        wprintf(L"   ");
        for (int j = 0; j < WORD_LEN; j++) {
            switch (results[i][j]) {
                case LETTER_UNKNOWN:
                    wprintf(L"\033[1;37m[%lc] \033[0m", guesses[i][j]);
                    break;
                case LETTER_ABSENT:
                    wprintf(L"\033[1;30m[%lc] \033[0m", guesses[i][j]);
                    break;
                case LETTER_PRESENT:
                    wprintf(L"\033[1;33m[%lc] \033[0m", guesses[i][j]);
                    break;
                case LETTER_CORRECT:
                    wprintf(L"\033[1;32m[%lc] \033[0m", guesses[i][j]);
                    break;
            }
        }
        wprintf(L"\n");
    }
}

void draw_keyboard(const LetterStatus keyboard_status[ALPHABET_SIZE]){
    int idx=0;
    wprintf(L"       \033[1;36mКЛАВИАТУРА\033[0m\n");
    const wchar_t* rows[3] = {
        L"ЁЙЦУКЕНГШЩЗХЪ",
        L"ФЫВАПРОЛДЖЭ",
        L"ЯЧСМИТЬБЮ"
    };
    for (int i=0;i<3;i++){
        for (int j=0;j<i*2;j++){
            wprintf(L" ");
        }
        for (int j=0;rows[i][j] != L'\0';j++){
            if (rows[i][j]==L'Ё'){
                idx=32;
            }
            else{
                idx=rows[i][j]-L'А';
            }
            switch (keyboard_status[idx]){ 
                case LETTER_UNKNOWN:
                    wprintf(L"\033[1;37m%lc \033[0m",rows[i][j]);
                    break;
                case LETTER_ABSENT:
                    wprintf(L"\033[1;30m%lc \033[0m",rows[i][j]);
                    break;
                case LETTER_PRESENT:
                    wprintf(L"\033[1;33m%lc \033[0m",rows[i][j]);
                    break;
                case LETTER_CORRECT:
                    wprintf(L"\033[1;32m%lc \033[0m",rows[i][j]);
                    break;
            }
        }
        wprintf(L"\n");
    }
}