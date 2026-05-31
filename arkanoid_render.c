#include "arkanoid.h"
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

static int get_brick_start_x(const GameState *state) {
    (void)state;
    return FIELD_LEFT + 1;
}

void arkanoid_render_menu(int selected) {
    const char *text;
    short fg;
    set_message("SELECT GAME", 0, 0);
    if (selected == 0) {
        text = "> Arkanoid";
        fg = COLOR_YELLOW;
    } else {
        text = "  Arkanoid";
        fg = COLOR_WHITE;
    }
    draw_text(2, 0, text, fg);
    if (selected == 1) {
        text = "> Tic-Tac-Toe";
        fg = COLOR_YELLOW;
    } else {
        text = "  Tic-Tac-Toe";
        fg = COLOR_WHITE;
    }
    draw_text(3, 0, text, fg);
    if (selected == 2) {
        text = "> Arkanoid settings";
        fg = COLOR_YELLOW;
    } else {
        text = "  Arkanoid settings";
        fg = COLOR_WHITE;
    }
    draw_text(4, 0, text, fg);
    if (selected == 3) {
        text = "> Tic-Tac-Toe settings";
        fg = COLOR_YELLOW;
    } else {
        text = "  Tic-Tac-Toe settings";
        fg = COLOR_WHITE;
    }
    draw_text(5, 0, text, fg);
    if (selected == 4) {
        text = "> Exit";
        fg = COLOR_YELLOW;
    } else {
        text = "  Exit";
        fg = COLOR_WHITE;
    }
    draw_text(6, 0, text, fg);
    draw_text(8, 0, "W/S = move, E = select, Q = quit", COLOR_GREEN);
}

void arkanoid_render_settings(int selected, const struct Settings *settings) {
    char buffer[80];
    const char *marker;
    short fg;
    const char *size_name;
    const char *speed_name;
    const char *paddle_name;
    const char *powerup_name;
    const char *random_name;

    set_message("ARKANOID SETTINGS", 0, 0);
    if (selected == 0) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    if (settings->field_size == 0) {
        size_name = "Small";
    } else if (settings->field_size == 1) {
        size_name = "Medium";
    } else {
        size_name = "Large";
    }
    snprintf(buffer, sizeof(buffer), "%s Size: %s", marker, size_name);
    draw_text(2, 0, buffer, fg);
    if (selected == 1) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    if (settings->speed == 0) {
        speed_name = "Slow";
    } else if (settings->speed == 1) {
        speed_name = "Medium";
    } else {
        speed_name = "Fast";
    }
    snprintf(buffer, sizeof(buffer), "%s Ball speed: %s", marker, speed_name);
    draw_text(3, 0, buffer, fg);
    if (selected == 2) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    if (settings->paddle_width <= 6) {
        paddle_name = "Small";
    } else if (settings->paddle_width <= 8) {
        paddle_name = "Normal";
    } else {
        paddle_name = "Wide";
    }
    snprintf(buffer, sizeof(buffer), "%s Paddle width: %s (%d)", marker, paddle_name, settings->paddle_width);
    draw_text(4, 0, buffer, fg);
    if (selected == 3) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    if (settings->powerups != 0) {
        powerup_name = "On";
    } else {
        powerup_name = "Off";
    }
    snprintf(buffer, sizeof(buffer), "%s Power-ups: %s", marker, powerup_name);
    draw_text(5, 0, buffer, fg);
    if (selected == 4) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    if (settings->random_levels != 0) {
        random_name = "On";
    } else {
        random_name = "Off";
    }
    snprintf(buffer, sizeof(buffer), "%s Random levels: %s", marker, random_name);
    draw_text(6, 0, buffer, fg);
    if (selected == 5) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Field color: %s", marker, color_option_name(settings->arkanoid_field_color));
    draw_text(7, 0, buffer, fg);
    if (selected == 6) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Ball color: %s", marker, color_option_name(settings->arkanoid_ball_color));
    draw_text(8, 0, buffer, fg);
    if (selected == 7) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Brick color: %s", marker, color_option_name(settings->arkanoid_brick_color));
    draw_text(9, 0, buffer, fg);
    if (selected == 8) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Strong brick: %s", marker,
             color_option_name(settings->arkanoid_strong_brick_color));
    draw_text(10, 0, buffer, fg);
    if (selected == 9) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Paddle color: %s", marker,
             color_option_name(settings->arkanoid_paddle_color));
    draw_text(11, 0, buffer, fg);
    if (selected == 10) {
        marker = ">";
        fg = COLOR_YELLOW;
    } else {
        marker = " ";
        fg = COLOR_WHITE;
    }
    snprintf(buffer, sizeof(buffer), "%s Back", marker);
    draw_text(13, 0, buffer, fg);
    draw_text(15, 0, "W/S = move, A/D = change, E = select, Q = back", COLOR_GREEN);
}

void arkanoid_render(const GameState *state, const struct Settings *settings) {
    char status[80];
    int field_right;
    int field_bottom;
    int brick_start_x;
    int r;
    int c;
    int y;
    int x;
    short field_fg;
    short ball_fg;
    short brick_fg;
    short strong_fg;
    short paddle_fg;

    field_fg = config_to_curses_color(settings->arkanoid_field_color);
    ball_fg = config_to_curses_color(settings->arkanoid_ball_color);
    brick_fg = config_to_curses_color(settings->arkanoid_brick_color);
    strong_fg = config_to_curses_color(settings->arkanoid_strong_brick_color);
    paddle_fg = config_to_curses_color(settings->arkanoid_paddle_color);

    set_message("ARKANOID", 0, 0);
    draw_text(1, 0, "A/D = move, SPACE = launch, Q = quit", COLOR_GREEN);
    snprintf(status, sizeof(status), "Score: %d  Bricks: %d", state->score, state->bricks_remaining);
    draw_text(2, 0, status, COLOR_WHITE);
    draw_text(3, 0, state->message, COLOR_GREEN);

    field_right = state->cols - 1;
    field_bottom = state->rows - 1;
    for (x = FIELD_LEFT; x <= field_right; x++) {
        set_cell('-', x, FIELD_TOP);
        set_cell('-', x, field_bottom);
    }
    for (y = FIELD_TOP; y <= field_bottom; y++) {
        set_cell('|', FIELD_LEFT, y);
        set_cell('|', field_right, y);
    }

    brick_start_x = get_brick_start_x(state);
    for (r = 0; r < state->brick_rows; r++) {
        y = BRICK_TOP + r;
        for (c = 0; c < state->brick_cols; c++) {
            int bx = brick_start_x + c * 2;
            int brick_type = state->bricks[r][c];
            if (brick_type == BRICK_NORMAL) {
                set_color_cell('#', bx, y, brick_fg, COLOR_BLACK);
                set_color_cell('#', bx + 1, y, brick_fg, COLOR_BLACK);
            } else if (brick_type == BRICK_STRONG) {
                set_color_cell('[', bx, y, strong_fg, COLOR_BLACK);
                set_color_cell(']', bx + 1, y, strong_fg, COLOR_BLACK);
            } else if (brick_type == BRICK_POWERUP) {
                set_color_cell('@', bx, y, COLOR_GREEN, COLOR_BLACK);
                set_color_cell('@', bx + 1, y, COLOR_GREEN, COLOR_BLACK);
            } else {
                set_color_cell(' ', bx, y, field_fg, COLOR_BLACK);
                set_color_cell(' ', bx + 1, y, field_fg, COLOR_BLACK);
            }
        }
    }

    for (x = state->paddle_x; x < state->paddle_x + state->paddle_width; x++) {
        set_color_cell('=', x, state->paddle_y, paddle_fg, COLOR_BLACK);
    }

    set_color_cell('O', state->ball.x, state->ball.y, ball_fg, COLOR_BLACK);

    if (state->powerup_active) {
        set_color_cell('*', state->powerup_x, state->powerup_y, COLOR_GREEN, COLOR_BLACK);
    }
}
