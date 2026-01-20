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
    wclear(win);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, "TicTacToe");
    for (int i = 0; i < BOARD_SIZE; ++i)
    {
        int actual_y = y_coord + i * 2;
        for (int j = 0; j < BOARD_SIZE; ++j)
        {
            int actual_x = x_coord + j * 2;
            if (i == CURS_Y && j == CURS_X)
                wattron(win, COLOR_PAIR(2));
            else
                wattron(win, COLOR_PAIR(1));
            mvwaddch(win, actual_y, actual_x, utils_cell_to_ch(board[i][j]));
            wattroff(win, COLOR_PAIR(1));
            wattroff(win, COLOR_PAIR(2));
            if (j < 2)
                mvwaddch(win, actual_y, actual_x + 1, '|');
        }
        if (i < 2)
            mvwprintw(win, actual_y + 1, x_coord, "%s", "-+-+-");
    }
    wrefresh(win);
}

int utils_cell_value(const Cell cell)
{
    if (cell == CELL_O)
        return 1;
    else if (cell == CELL_X)
        return -1;
    else if (cell == CELL_EMPTY)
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