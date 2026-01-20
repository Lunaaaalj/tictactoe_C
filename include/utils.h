#ifndef UTILS_H
#define UTILS_H

#include <curses.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
    CELL_EMPTY,
    CELL_X,
    CELL_O,
} Cell;

typedef enum
{
    PLAYER_O,
    PLAYER_X,
    PLAYER_NAN
} player;

void utils_kill(const char *msg, WINDOW **CURSES_WIN);
void utils_draw_board(const Cell board[][3], WINDOW *win, int CURS_X, int CURS_Y, player turn);
char utils_cell_to_ch(const Cell cell);
player utils_check_winner(const Cell board[][3]);
int utils_cell_value(const Cell cell);
char *utils_player_to_str(player turn);
Cell utils_player_to_cell(player turn);
void utils_player_toggle(player *turn);

#endif // UTILS_H