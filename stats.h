#ifndef STATS_H
#define STATS_H
#include "wordle.h"
#include <stdbool.h>
#include <stdio.h>
#include <wchar.h>
void update_stats(PlayerStats* stats, bool is_win);
void print_stats(const PlayerStats* stats);
int save_stats(const PlayerStats* stats);
int load_stats(PlayerStats* stats);
#endif