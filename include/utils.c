#include "utils.h"

#define BOARD_SIZE 3
#define WIN_SUM_O BOARD_SIZE
#define WIN_SUM_X -BOARD_SIZE

void utils_kill(const char *msg, WINDOW **CURSES_WIN)
{
    int it = 0;
    while (CURSES_WIN[it])
    {
        delwin(CURSES_WIN[it]);
        ++it;
    }
    endwin();
    printf("%s", msg);
    exit(1);
}

char utils_cell_to_ch(const Cell cell)
{
    if (cell == CELL_EMPTY)
        return ' ';
    else if (cell == CELL_O)
        return 'O';
    else if (cell == CELL_X)
        return 'X';
    else
    {
        WINDOW *windows[1] = {NULL};
        utils_kill("[FATAL ERROR] -- utils_cell_to_ch(const Cell) received unkown value", windows);
    }
    return ' ';
}

void utils_draw_board(const Cell board[][3], WINDOW *win, int CURS_X, int CURS_Y)
{
    int X_MAX, Y_MAX;
    getmaxyx(win, Y_MAX, X_MAX);
    int x_coord = X_MAX / 2 - 2;
    int y_coord = Y_MAX / 2 - 2;
    mvwprintw(win,
              y_coord, x_coord, "%c|%c|%c",
              utils_cell_to_ch(board[0][0]),
              utils_cell_to_ch(board[0][1]),
              utils_cell_to_ch(board[0][2]));
    mvwprintw(win, y_coord + 1, x_coord, "-+-+-");
    mvwprintw(win,
              y_coord + 2, x_coord, "%c|%c|%c",
              utils_cell_to_ch(board[1][0]),
              utils_cell_to_ch(board[1][1]),
              utils_cell_to_ch(board[1][2]));
    mvwprintw(win, y_coord + 3, x_coord, "-+-+-");
    mvwprintw(win,
              y_coord + 4, x_coord, "%c|%c|%c",
              utils_cell_to_ch(board[2][0]),
              utils_cell_to_ch(board[2][1]),
              utils_cell_to_ch(board[2][2]));
}

int utils_cell_value(const Cell cell)
{
    if (cell == PLAYER_O)
        return 1;
    else if (cell == PLAYER_X)
        return -1;
    else if (cell == PLAYER_NAN)
        return 0;
    else
    {
        WINDOW *windows[1] = {NULL};
        utils_kill("[ERROR] -- utils_cell_value(const Cell) recieved an unknown value", windows);
    }
}

player utils_check_winner(const Cell board[][3])
{
    int i, j;
    Cell cell;
    int points_v, points_h, points_dl = 0, points_dr = 0;
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        points_dl += utils_cell_value(board[i][i]);
        points_dr += utils_cell_value(board[i][(BOARD_SIZE - 1) - i]);
        points_v = points_h = 0;
        for (j = 0; j < BOARD_SIZE; ++j)
        {
            points_h += utils_cell_value(board[i][j]);
            points_v += utils_cell_value(board[j][i]);
        }
        if (points_v == WIN_SUM_O || points_h == WIN_SUM_O || points_dl == WIN_SUM_O || points_dr == WIN_SUM_O) // PLAYER_O RETURNS +1
            return PLAYER_O;
        else if (points_v == WIN_SUM_X || points_h == WIN_SUM_X || points_dl == WIN_SUM_X || points_dr == WIN_SUM_X) // PLAYER_X RETURNS -1
            return PLAYER_X;
        else
            continue; // EMPTY RETURNS 0
    }
    return PLAYER_NAN;
}