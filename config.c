#include "config.h"
#include "world.h"

void settings_init_defaults(struct Settings *s) {
    s->field_size = 1;
    s->speed = 1;
    s->paddle_width = 8;
    s->powerups = 1;
    s->random_levels = 0;
    s->ttt_size = 3;
    s->arkanoid_field_color = COLOR_OPTION_BLUE;
    s->arkanoid_ball_color = COLOR_OPTION_CYAN;
    s->arkanoid_brick_color = COLOR_OPTION_YELLOW;
    s->arkanoid_strong_brick_color = COLOR_OPTION_RED;
    s->arkanoid_paddle_color = COLOR_OPTION_WHITE;
    s->ttt_x_color = COLOR_OPTION_RED;
    s->ttt_o_color = COLOR_OPTION_CYAN;
    s->ttt_field_color = COLOR_OPTION_WHITE;
}

short config_to_curses_color(int option) {
    if (option < 0 || option >= COLOR_COUNT) {
        return COLOR_WHITE;
    }
    return (short)option;
}

const char *color_option_name(int option) {
    switch (option) {
        case COLOR_OPTION_BLACK:
            return "Black";
        case COLOR_OPTION_RED:
            return "Red";
        case COLOR_OPTION_GREEN:
            return "Green";
        case COLOR_OPTION_YELLOW:
            return "Yellow";
        case COLOR_OPTION_BLUE:
            return "Blue";
        case COLOR_OPTION_MAGENTA:
            return "Magenta";
        case COLOR_OPTION_CYAN:
            return "Cyan";
        case COLOR_OPTION_WHITE:
            return "White";
        default:
            return "Unknown";
    }
}

int settings_menu_count(int settings_type) {
    if (settings_type == 0) {
        return 11;
    }
    return 5;
}

int settings_is_back(int settings_type, int selected) {
    if (settings_type == 0) {
        return selected == 10;
    }
    return selected == 4;
}

static int next_color(int current, int delta) {
    int next = current + delta;
    if (next < COLOR_OPTION_BLACK) {
        next = COLOR_OPTION_WHITE;
    }
    if (next > COLOR_OPTION_WHITE) {
        next = COLOR_OPTION_BLACK;
    }
    return next;
}

static int ttt_size_step(int current, int delta) {
    static const int sizes[] = {3, 5, 7, 9};
    int i;
    int index = 0;
    for (i = 0; i < 4; i++) {
        if (sizes[i] == current) {
            index = i;
            break;
        }
    }
    index = index + delta;
    if (index < 0) {
        index = 3;
    }
    if (index > 3) {
        index = 0;
    }
    return sizes[index];
}

void settings_apply(struct Settings *s, int settings_type, int selected, int direction) {
    if (settings_type == 0) {
        switch (selected) {
            case 0:
                if (direction < 0 && s->field_size > 0) {
                    s->field_size = s->field_size - 1;
                }
                if (direction > 0 && s->field_size < 2) {
                    s->field_size = s->field_size + 1;
                }
                break;
            case 1:
                if (direction < 0 && s->speed > 0) {
                    s->speed = s->speed - 1;
                }
                if (direction > 0 && s->speed < 2) {
                    s->speed = s->speed + 1;
                }
                break;
            case 2:
                if (direction < 0 && s->paddle_width > 6) {
                    s->paddle_width = s->paddle_width - 2;
                }
                if (direction > 0 && s->paddle_width < 10) {
                    s->paddle_width = s->paddle_width + 2;
                }
                break;
            case 3:
                if (direction < 0) {
                    s->powerups = 0;
                }
                if (direction > 0) {
                    s->powerups = 1;
                }
                break;
            case 4:
                if (direction < 0) {
                    s->random_levels = 0;
                }
                if (direction > 0) {
                    s->random_levels = 1;
                }
                break;
            case 5:
                s->arkanoid_field_color = next_color(s->arkanoid_field_color, direction);
                break;
            case 6:
                s->arkanoid_ball_color = next_color(s->arkanoid_ball_color, direction);
                break;
            case 7:
                s->arkanoid_brick_color = next_color(s->arkanoid_brick_color, direction);
                break;
            case 8:
                s->arkanoid_strong_brick_color = next_color(s->arkanoid_strong_brick_color, direction);
                break;
            case 9:
                s->arkanoid_paddle_color = next_color(s->arkanoid_paddle_color, direction);
                break;
            default:
                break;
        }
    } else {
        switch (selected) {
            case 0:
                s->ttt_size = ttt_size_step(s->ttt_size, direction);
                break;
            case 1:
                s->ttt_x_color = next_color(s->ttt_x_color, direction);
                break;
            case 2:
                s->ttt_o_color = next_color(s->ttt_o_color, direction);
                break;
            case 3:
                s->ttt_field_color = next_color(s->ttt_field_color, direction);
                break;
            default:
                break;
        }
    }
}
