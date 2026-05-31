#include "tictactoe.h"
#include "config.h"
#include "world.h"
#include <stdio.h>

static void draw_text(int y, int x, const char *text, short fg) {
    int col = x;
    const char *p;
    if (text == NULL) {
        return;
    }
    for (p = text; p != NULL && *p != '\0'; p++) {
        set_color_cell((unsigned char)*p, col, y, fg, COLOR_BLACK);
        col++;
    }
}

void ttt_render_settings(int selected, const struct Settings *settings) {
    char buffer[80];
    const char *marker;
    short fg;

    set_message("TIC-TAC-TOE SETTINGS", 0, 0);
    if (selected == 0) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Play field: %dx%d (win 3 in row)", marker, settings->ttt_size,
             settings->ttt_size);
    draw_text(2, 0, buffer, fg);
    if (selected == 1) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s X color: %s", marker, color_option_name(settings->ttt_x_color));
    draw_text(4, 0, buffer, fg);
    if (selected == 2) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s O color: %s", marker, color_option_name(settings->ttt_o_color));
    draw_text(5, 0, buffer, fg);
    if (selected == 3) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Field color: %s", marker, color_option_name(settings->ttt_field_color));
    draw_text(6, 0, buffer, fg);
    if (selected == 4) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Back", marker);
    draw_text(8, 0, buffer, fg);
    draw_text(10, 0, "W/S = move, A/D = change, E = select, Q = back", COLOR_GREEN);
}

void ttt_render_board(const struct TttState *state, const struct Settings *settings) {
    int dim = state->dim;
    int game_size = state->cells;
    char line[128];
    char hint[48];
    int row;
    int y;
    int x;
    int pos;
    int index;
    short field_fg;
    short x_fg;
    short o_fg;

    field_fg = config_to_curses_color(settings->ttt_field_color);
    x_fg = config_to_curses_color(settings->ttt_x_color);
    o_fg = config_to_curses_color(settings->ttt_o_color);

    line[0] = ' ';
    line[1] = ' ';
    pos = 2;
    index = 0;
    while (index < game_size) {
        line[pos] = (char)('1' + index);
        line[pos + 1] = ' ';
        pos = pos + 2;
        index = index + 1;
    }
    line[pos] = '\0';
    set_message(line, 0, 0);

    row = 1;
    y = 0;
    while (y < dim) {
        if ((y % 2) == 0) {
            line[0] = (char)('1' + (y / 2));
        } else {
            line[0] = ' ';
        }
        line[1] = ' ';
        pos = 2;
        x = 0;
        while (x < dim) {
            char cell = state->board[y][x];
            if (cell == 'X') {
                line[pos] = 'X';
            } else if (cell == 'O') {
                line[pos] = 'O';
            } else {
                line[pos] = cell;
            }
            pos = pos + 1;
            x = x + 1;
        }
        line[pos] = '\0';
        set_message(line, 0, row);
        {
            int draw_col = 2;
            x = 0;
            while (x < dim) {
                char cell = state->board[y][x];
                if (cell == 'X') {
                    set_color_cell('X', draw_col, row, x_fg, COLOR_BLACK);
                } else if (cell == 'O') {
                    set_color_cell('O', draw_col, row, o_fg, COLOR_BLACK);
                } else {
                    set_color_cell(cell, draw_col, row, field_fg, COLOR_BLACK);
                }
                draw_col = draw_col + 1;
                x = x + 1;
            }
        }
        y = y + 1;
        row = row + 1;
    }
    set_message(state->status, 0, row + 1);
    snprintf(hint, sizeof(hint), "Row/col 1-%d. Q = menu", game_size);
    draw_text(row + 3, 0, hint, COLOR_GREEN);
}
