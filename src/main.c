#include <stdio.h>
#include <curses.h>
#include "utils.c"
// #include "utils.h"

int main()
{
    start_color();

    use_default_colors();

    init_pair(1, -1, -1);
    init_pair(2, -1, COLOR_WHITE);

    Cell board[3][3];
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            board[i][j] = CELL_EMPTY;
        }
    }
    initscr();
    noecho();
    curs_set(0);
    int Y_MAX, X_MAX;
    int H_LENGTH = 20;
    int V_LENGTH = 11;
    int x_curs, y_curs;
    x_curs = y_curs = 1;
    getmaxyx(stdscr, Y_MAX, X_MAX);
    if (Y_MAX < V_LENGTH || X_MAX < H_LENGTH || X_MAX < 0 || Y_MAX < 0)
    {
        WINDOW *windows[2] = {NULL};
        utils_kill("[ERROR] -- Terminal window is too small\n", windows);
    }
    WINDOW *win = newwin(V_LENGTH, H_LENGTH, Y_MAX / 2 - V_LENGTH / 2, X_MAX / 2 - H_LENGTH / 2);
    box(win, 0, 0);
    mvwprintw(win, 0, 2, "TicTacToe");
    utils_draw_board(board, win);
    wrefresh(win);
    int ch;
    while ((ch = wgetch(win)) != 'q')
    {
        utils_draw_board(board, win);
        wrefresh(win);
        switch (ch)
        {
        case KEY_RESIZE:
            getmaxyx(stdscr, Y_MAX, X_MAX);
            if (Y_MAX < V_LENGTH || X_MAX < H_LENGTH || X_MAX < 0 || Y_MAX < 0)
            {
                WINDOW *windows[2] = {win, NULL};
                utils_kill("[FATAL ERROR] -- Terminal window is too small\n", windows);
            }
            clear();
            mvwin(win, Y_MAX / 2 - V_LENGTH / 2, X_MAX / 2 - H_LENGTH / 2);
            refresh();
            break;
        default:
            break;
        }
    }
    WINDOW *windows[2] = {win, NULL};
    utils_kill("Bye!\n", windows);
}