#include "stats.h"

void update_stats(PlayerStats* stats, bool is_win){
    stats->games_played++;
    if (is_win) {
        stats->wins++;
        stats->current_streak++;
        if (stats->current_streak > stats->max_streak) {
            stats->max_streak = stats->current_streak;
        }
    } 
    else {
        stats->current_streak = 0;
    }
}   

void print_stats(const PlayerStats* stats) {
    wprintf(L"Games Played: %d\n", stats->games_played);
    wprintf(L"Wins: %d\n", stats->wins);
    wprintf(L"Current Streak: %d\n", stats->current_streak);
    wprintf(L"Max Streak: %d\n", stats->max_streak);
}

int save_stats(const PlayerStats* stats) {
    FILE* file = fopen("scores.txt", "w");
    if (!file) {
        return -1; 
    }
    fprintf(file, "%d %d %d %d", stats->games_played, stats->wins, stats->current_streak, stats->max_streak);
    fclose(file);
    return 0; 
}