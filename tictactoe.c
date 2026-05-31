#include "tictactoe.h"
#include <stdio.h>
#include <string.h>

int ttt_board_dim(int cells) {
    if (cells < TTT_MIN_CELLS) {
        cells = TTT_MIN_CELLS;
    }
    if (cells > TTT_MAX_CELLS) {
        cells = TTT_MAX_CELLS;
    }
    return cells * 2 - 1;
}

int ttt_playable_cells(int board_dim) {
    return (board_dim + 1) / 2;
}

static int ttt_clamp_cells(int cells) {
    if (cells < TTT_MIN_CELLS) {
        return TTT_MIN_CELLS;
    }
    if (cells > TTT_MAX_CELLS) {
        return TTT_MAX_CELLS;
    }
    return cells;
}

static int ttt_check_win(char board[TTT_MAX_DIM][TTT_MAX_DIM], char player, int dim) {
    int y = 0;
    while (y < dim) {
        if ((y % 2) == 0) {
            int x = 0;
            while (x <= dim - 5) {
                if (board[y][x] == player && board[y][x + 2] == player && board[y][x + 4] == player) {
                    return 1;
                }
                x = x + 2;
            }
        }
        y = y + 1;
    }
    {
        int x = 0;
        while (x < dim) {
            if ((x % 2) == 0) {
                int yy = 0;
                while (yy <= dim - 5) {
                    if (board[yy][x] == player && board[yy + 2][x] == player && board[yy + 4][x] == player) {
                        return 1;
                    }
                    yy = yy + 2;
                }
            }
            x = x + 1;
        }
    }
    {
        int yy = 0;
        while (yy <= dim - 5) {
            int xx = 0;
            while (xx <= dim - 5) {
                if (board[yy][xx] == player && board[yy + 2][xx + 2] == player &&
                    board[yy + 4][xx + 4] == player) {
                    return 1;
                }
                xx = xx + 2;
            }
            yy = yy + 2;
        }
    }
    {
        int yy = 0;
        while (yy <= dim - 5) {
            int xx = 4;
            while (xx < dim) {
                if (board[yy][xx] == player && board[yy + 2][xx - 2] == player &&
                    board[yy + 4][xx - 4] == player) {
                    return 1;
                }
                xx = xx + 2;
            }
            yy = yy + 2;
        }
    }
    return 0;
}

void ttt_init(struct TttState *state, const struct Settings *settings) {
    int dim;
    int y;
    int x;
    int cells;

    cells = ttt_clamp_cells(settings->ttt_size);
    dim = ttt_board_dim(cells);
    memset(state, 0, sizeof(*state));
    state->cells = cells;
    state->dim = dim;
    state->current_player = 'X';
    state->input_step = 0;
    state->finished = 0;
    state->max_moves = cells * cells;
    snprintf(state->status, sizeof(state->status), "Player %c: row (1-%d)", state->current_player, cells);

    y = 0;
    while (y < dim) {
        x = 0;
        while (x < dim) {
            if ((y % 2) == 1) {
                state->board[y][x] = '-';
            } else if ((x % 2) == 1) {
                state->board[y][x] = '|';
            } else {
                state->board[y][x] = ' ';
            }
            x = x + 1;
        }
        y = y + 1;
    }
}

int ttt_handle_key(struct TttState *state, int key) {
    int row;
    int col;
    int board_y;
    int board_x;
    int max_key;

    if (state->finished) {
        return 1;
    }

    max_key = '0' + state->cells;
    if (key < '1' || key > max_key) {
        return 0;
    }

    if (state->input_step == 0) {
        state->pending_row = key - '0';
        state->input_step = 1;
        snprintf(state->status, sizeof(state->status), "Player %c: column (1-%d)", state->current_player,
                 state->cells);
        return 0;
    }

    row = state->pending_row;
    col = key - '0';
    state->input_step = 0;
    if (row < 1 || row > state->cells || col < 1 || col > state->cells) {
        snprintf(state->status, sizeof(state->status), "Invalid (1-%d). Row:", state->cells);
        return 0;
    }

    board_y = (row - 1) * 2;
    board_x = (col - 1) * 2;
    if (state->board[board_y][board_x] != ' ') {
        snprintf(state->status, sizeof(state->status), "Busy. Player %c: row (1-%d)", state->current_player,
                 state->cells);
        return 0;
    }

    state->board[board_y][board_x] = state->current_player;
    state->move_count = state->move_count + 1;

    if (ttt_check_win(state->board, state->current_player, state->dim)) {
        snprintf(state->status, sizeof(state->status), "Player %c wins!", state->current_player);
        state->finished = 1;
        return 1;
    }
    if (state->move_count >= state->max_moves) {
        snprintf(state->status, sizeof(state->status), "Draw!");
        state->finished = 1;
        return 1;
    }

    if (state->current_player == 'X') {
        state->current_player = 'O';
    } else {
        state->current_player = 'X';
    }
    snprintf(state->status, sizeof(state->status), "Player %c: row (1-%d)", state->current_player, state->cells);
    return 0;
}
