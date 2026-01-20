#include <stdio.h>
#include <curses.h>
#include "utils.c"
// #include "utils.h"

int main()
{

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
    start_color();
    use_default_colors();
    init_pair(1, -1, -1);
    init_pair(2, -1, COLOR_WHITE);
    int Y_MAX, X_MAX, Ywin_MAX, Xwin_MAX;
    int H_LENGTH = 20;
    int V_LENGTH = 11;
    int x_curs, y_curs;
    x_curs = y_curs = 1;
    player TURN = PLAYER_X;
    player winner = PLAYER_NAN;
    getmaxyx(stdscr, Y_MAX, X_MAX);
    if (Y_MAX < V_LENGTH || X_MAX < H_LENGTH || X_MAX < 0 || Y_MAX < 0)
    {
        WINDOW *windows[2] = {NULL};
        utils_kill("[ERROR] -- Terminal window is too small\n", windows);
    }
    WINDOW *win = newwin(V_LENGTH, H_LENGTH, Y_MAX / 2 - V_LENGTH / 2, X_MAX / 2 - H_LENGTH / 2);
    keypad(win, true);
    getmaxyx(win, Ywin_MAX, Xwin_MAX);
    utils_draw_board(board, win, x_curs, y_curs, TURN);
    int ch;
    while (winner == PLAYER_NAN && (ch = wgetch(win)) != 'q')
    {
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
        case 'j':
        case KEY_DOWN:
            if (y_curs < BOARD_SIZE - 1)
                ++y_curs;
            break;
        case 'k':
        case KEY_UP:
            if (y_curs > 0)
                --y_curs;
            break;
        case 'h':
        case KEY_LEFT:
            if (x_curs > 0)
                --x_curs;
            break;
        case 'l':
        case KEY_RIGHT:
            if (x_curs < BOARD_SIZE - 1)
                ++x_curs;
            break;
        case KEY_ENTER:
        case '\n':
        case '\r':
            if (board[y_curs][x_curs] == CELL_EMPTY)
            {
                board[y_curs][x_curs] = utils_player_to_cell(TURN);
                utils_player_toggle(&TURN);
            }
            break;
        default:
            break;
        }
        utils_draw_board(board, win, x_curs, y_curs, TURN);
        if ((winner = utils_check_winner(board)) != PLAYER_NAN || utils_board_is_full(board))
        {
            char *str = utils_winner_to_str(winner);
            mvwprintw(win, Ywin_MAX - 1, Xwin_MAX / 2 - strlen(str) / 2, "%s", str);
            wrefresh(win);
            while (true)
            {
                if ((ch = wgetch(win)) == '\n' || ch == KEY_ENTER || ch == '\r')
                {
                    utils_reset(board, &TURN, &winner, &x_curs, &y_curs);
                    utils_draw_board(board, win, x_curs, y_curs, TURN);
                    break;
                }
                else if (ch == 'q')
                    break;
            }
        }
    }
    WINDOW *windows[2] = {win, NULL};
    utils_kill("Bye!", windows);
}