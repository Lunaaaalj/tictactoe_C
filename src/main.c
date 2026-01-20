#include <stdio.h>
#include <curses.h>
// #include "utils.h"

int main()
{
    initscr();
    curs_set(0);
    int Y_MAX, X_MAX;
    getmaxyx(stdscr, Y_MAX, X_MAX);
    int H_LENGTH = 20;
    int V_LENGTH = 10;
    WINDOW *win = newwin(V_LENGTH, H_LENGTH, Y_MAX / 2 - V_LENGTH / 2, X_MAX / 2 - H_LENGTH / 2);
    box(win, 0, 0);
    mvwprintw(win, 0, 1, "TicTacToe");
    wrefresh(win);
    int ch;
    while ((ch = wgetch(win)) != 'q')
    {
        switch (ch)
        {
        case KEY_RESIZE:
            getmaxyx(stdscr, Y_MAX, X_MAX);
            wclear(win);
            mvwin(win, Y_MAX / 2 - V_LENGTH / 2, X_MAX / 2 - H_LENGTH / 2);
            wrefresh(win);
            break;
        default:
            break;
        }
    }
    delwin(win);
    endwin();
    return 0;
}