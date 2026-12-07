#include "stats.h"

void update_stats(PlayerStats* stats, bool is_win){
    if (!stats) return;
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
    if (!stats){ 
        return;
    }   
    wprintf(L"\033[1;37mGames Played: %d\033[0m\n", stats->games_played);
    wprintf(L"\033[1;37mWins: %d\n", stats->wins);
    wprintf(L"\033[1;37mCurrent Streak: %d\033[0m\n", stats->current_streak);
    wprintf(L"\033[1;37mMax Streak: %d\033[0m\n", stats->max_streak);
}

int load_stats(PlayerStats* stats){
    if (!stats) return -1;
    FILE* file = fopen("scores.txt", "r");
    if (!file){
        *stats = (PlayerStats){0, 0, 0, 0};
        return -1;
    }
    int read_counts = fscanf(file, "%d %d %d %d",&stats->games_played, &stats->wins,&stats->current_streak,&stats->max_streak);
    fclose(file);
    if (read_counts!=4){
        *stats = (PlayerStats){0, 0, 0, 0};
        return -1;
    }
    return 0;
}

int save_stats(const PlayerStats* stats) {
    if (!stats) return -1;
    FILE* file = fopen("scores.txt", "w");
    if (!file) {
        return -1; 
    }
    fprintf(file, "%d %d %d %d", stats->games_played, stats->wins, stats->current_streak, stats->max_streak);
    fclose(file);
    return 0; 
}