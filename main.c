#include <wchar.h>
#include <stdio.h>
#include <stdlib.h>
#include <wctype.h>
#include <stdbool.h>
#include <time.h>
#include <locale.h>
#include "compareguess.h"
#include "randword.h"
#include "stats.h"
#include "keyboard.h"
#include "wordle.h"

int main(void) {
    setlocale(LC_ALL, "");
    srand(time(NULL));

    PlayerStats stats;
    PlayerStats *pstats = &stats;
    load_stats(pstats);

    wchar_t play_again = L'д';
    while (towlower(play_again) == L'д') {
        wchar_t secret_word[WORD_LEN + 1];
        if (!random_word("words.txt", secret_word)) {
            wprintf(L"Ошибка чтения words.txt\n");
            return 1;
        }

        wchar_t guesses[MAX_ATTEMPTS][WORD_LEN + 1];
        LetterStatus results[MAX_ATTEMPTS][WORD_LEN];
        LetterStatus keyboard_status[ALPHABET_SIZE];

        for (int i = 0; i < MAX_ATTEMPTS; i++) {
            for (int j = 0; j < WORD_LEN; j++) {
                guesses[i][j] = L' ';
                results[i][j] = LETTER_UNKNOWN;
            }
            guesses[i][WORD_LEN] = L'\0';
        }
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            keyboard_status[i] = LETTER_UNKNOWN;
        }

        bool is_win = false;
        int attempt = 0;

        while (attempt < MAX_ATTEMPTS) {
            draw_guesses(guesses, results);
            draw_keyboard(keyboard_status);

            wchar_t input[128];
            wprintf(L"\033[1;37m\nПопытка %d из %d. Введите слово из 5 букв: \033[0m", attempt + 1, MAX_ATTEMPTS);
            wscanf(L"%127ls", input);

            if (!check_word("words.txt", input)) {
                wprintf(L"\033[1;31mТакого слова нет в словаре или неверная длина! Нажмите Enter...\033[0m");
                while (getwchar() != L'\n');
                getwchar();
                continue;
            }

            compare_guess(input, secret_word, results[attempt]);
            update_keyboard(input, results[attempt], keyboard_status);

            for (int j = 0; j < WORD_LEN; j++) {
                guesses[attempt][j] = towupper(input[j]);
            }
            guesses[attempt][WORD_LEN] = L'\0';

            attempt++;

            if (wcscmp(input, secret_word) == 0) {
                is_win = true;
                break;
            }
        }

        draw_guesses(guesses, results);
        draw_keyboard(keyboard_status);

        if (is_win) {
            wprintf(L"\033[1;37m\nПобеда! Загаданное слово: %ls\n\n\033[0m", secret_word);
        } else {
            wprintf(L"\033[1;37m\nВы проиграли! Было загадано: %ls\n\n\033[0m", secret_word);
        }

        update_stats(pstats, is_win);
        save_stats(pstats);
        print_stats(pstats);

        wprintf(L"\n\033[1;37mСыграть ещё раз? (д/н): \033[0m");
        wscanf(L" %lc", &play_again);
    }

    return 0;
}