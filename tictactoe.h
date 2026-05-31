#ifndef TICTACTOE_H
#define TICTACTOE_H

#include "config.h"

#define TTT_MAX_DIM 17
#define TTT_MIN_CELLS 3
#define TTT_MAX_CELLS 9

/* ttt_size v nastaveniach = pocet hiernych poloziek na stranu (3, 5, 7, 9) */
int ttt_board_dim(int cells);
int ttt_playable_cells(int board_dim);

struct TttState {
    char board[TTT_MAX_DIM][TTT_MAX_DIM];
    int dim;
    int cells;
    char current_player;
    int move_count;
    int max_moves;
    int input_step;
    int pending_row;
    char status[64];
    int finished;
};

void ttt_init(struct TttState *state, const struct Settings *settings);
int ttt_handle_key(struct TttState *state, int key);
void ttt_render_settings(int selected, const struct Settings *settings);
void ttt_render_board(const struct TttState *state, const struct Settings *settings);

#endif
