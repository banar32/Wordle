#include <wchar.h>
#include <stdio.h>
#include <stdlib.h>
#include <wctype.h>
#include "wordle.h"
#include "randword.h"

int random_word(const char *Originfile, wchar_t *ans_word){
    FILE *f = fopen(Originfile, "r");
    if (f == NULL) return 0;

    wchar_t line[128];
    int nice_words = 0;
    while (fgetws(line,128,f)){
        line[wcscspn(line, L"\r\n ")] = L'\0';
        for (int i = 0; i < (int)wcslen(line);i++){
            line[i] = towlower(line[i]);
        }
        if (wcslen(line) == WORD_LEN){
            nice_words++;
        }
    }
    if (nice_words == 0){
        fclose(f);
        return 0;
    }
    int randind = rand() % nice_words;
    rewind(f);
    int cnt = 0;
    while (fgetws(line,128,f)){
        line[wcscspn(line, L"\r\n ")] = L'\0';
        for (int i = 0;i < (int)wcslen(line);i++){
            line[i] = towlower(line[i]);
        }
        if (wcslen(line) == WORD_LEN){
            if (cnt == randind){
                wcscpy(ans_word,line);
                fclose(f);
                return 1;
            }
            cnt++;
        }
    }
    fclose(f);
    return 0;
}
int check_word(const char *Originfile,wchar_t *checking_word){
    if (wcslen(checking_word) != WORD_LEN){
        return 0;
    }
    for (int i = 0; i < WORD_LEN; i++){
        checking_word[i] = towlower(checking_word[i]);
    }
    FILE *f = fopen(Originfile, "r");
    if (f == NULL) return 0;
    wchar_t line[128];
    while (fgetws(line,128,f)){
        line[wcscspn(line,L"\r\n ")] = L'\0';
        for (int i = 0;i < (int)wcslen(line);i++){
            line[i] = towlower(line[i]);
        }
        if (wcscmp(line,checking_word) == 0){
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}