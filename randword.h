#ifndef RANDWORD_H
#define RANDWORD_H

#include <wchar.h>

int random_word(const char *Originfile, wchar_t *ans_word);
int check_word(const char *Originfile,wchar_t *checking_word);

#endif