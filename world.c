/*
 * world.c - implementácia knižnice world (ncurses).
 * Všetky volania ncurses sú len v tomto súbore.
 */

#define _DEFAULT_SOURCE

#include "world.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORLD_MAX_COLS 256
#define WORLD_MAX_ROWS 80

struct screen_cell {
    int character;
    short front_color;
    short back_color;
    int use_color;
};

static struct screen_cell screen_buffer[WORLD_MAX_ROWS][WORLD_MAX_COLS];
static int buffer_cols = 80;
static int buffer_rows = 24;
static int speed_ms = 100;
static int world_running = 0;
static int color_pairs[COLOR_COUNT][COLOR_COUNT];

static void world_init_colors(void) {
    int fg;
    int bg;
    start_color();
    use_default_colors();
    for (fg = 0; fg < COLOR_COUNT; fg++) {
        for (bg = 0; bg < COLOR_COUNT; bg++) {
            int pair = fg * COLOR_COUNT + bg + 1;
            init_pair(pair, (short)fg, (short)bg);
            color_pairs[fg][bg] = pair;
        }
    }
}

static void world_flush_to_curses(void) {
    int y;
    int x;
    clear();
    for (y = 0; y < buffer_rows && y < LINES; y++) {
        for (x = 0; x < buffer_cols && x < COLS; x++) {
            struct screen_cell *cell = &screen_buffer[y][x];
            if (cell->character == 0) {
                continue;
            }
            if (cell->use_color) {
                int fg = cell->front_color;
                int bg = cell->back_color;
                if (fg < 0 || fg >= COLOR_COUNT) {
                    fg = COLOR_WHITE;
                }
                if (bg < 0 || bg >= COLOR_COUNT) {
                    bg = COLOR_BLACK;
                }
                attron(COLOR_PAIR(color_pairs[fg][bg]));
                mvaddch(y, x, cell->character);
                attroff(COLOR_PAIR(color_pairs[fg][bg]));
            } else {
                mvaddch(y, x, cell->character);
            }
        }
    }
    refresh();
}

static void world_fill_event(struct event *event, int ch) {
    event->width = COLS;
    event->height = LINES;
    event->mouse_x = 0;
    event->mouse_y = 0;
    event->mouse_left = 0;
    event->mouse_right = 0;
    event->mouse_middle = 0;
    event->alt_key = 0;
    event->time_ms = 0;

    if (ch == ERR) {
        event->type = EVENT_TIMEOUT;
        event->key = 0;
    } else if (ch == KEY_RESIZE) {
        event->type = EVENT_RESIZE;
        event->key = KEY_RESIZE;
    } else if (ch == 27) {
        event->type = EVENT_ESC;
        event->key = 27;
    } else {
        event->type = EVENT_KEY;
        event->key = ch;
    }
}

void set_cell(int character, int x, int y) {
    if (x < 0 || y < 0 || x >= WORLD_MAX_COLS || y >= WORLD_MAX_ROWS) {
        return;
    }
    if (x >= buffer_cols || y >= buffer_rows) {
        return;
    }
    screen_buffer[y][x].character = character;
    screen_buffer[y][x].use_color = 0;
}

void set_color_cell(int character, int x, int y, short front_color, short back_color) {
    if (x < 0 || y < 0 || x >= WORLD_MAX_COLS || y >= WORLD_MAX_ROWS) {
        return;
    }
    if (x >= buffer_cols || y >= buffer_rows) {
        return;
    }
    screen_buffer[y][x].character = character;
    screen_buffer[y][x].front_color = front_color;
    screen_buffer[y][x].back_color = back_color;
    screen_buffer[y][x].use_color = 1;
}

void set_message(const char *message, int x, int y) {
    int col;
    const char *p;
    if (message == NULL) {
        return;
    }
    col = x;
    for (p = message; *p != '\0'; p++) {
        if (col >= buffer_cols) {
            break;
        }
        set_cell((unsigned char)*p, col, y);
        col++;
    }
}

void clear_screen(void) {
    int y;
    int x;
    for (y = 0; y < WORLD_MAX_ROWS; y++) {
        for (x = 0; x < WORLD_MAX_COLS; x++) {
            screen_buffer[y][x].character = ' ';
            screen_buffer[y][x].use_color = 0;
        }
    }
}

void game_speed(int value) {
    if (value > 0) {
        speed_ms = value;
    }
}

int start_world(void *(*init_game)(void), int (*world_event)(struct event *event, void *game),
                void (*destroy_game)(void *game)) {
    void *game;
    struct event event;
    int ch;
    int result;

    if (initscr() == NULL) {
        return 1;
    }
    if (!has_colors()) {
        endwin();
        return 1;
    }

    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    world_init_colors();

    buffer_cols = COLS;
    buffer_rows = LINES;
    if (buffer_cols > WORLD_MAX_COLS) {
        buffer_cols = WORLD_MAX_COLS;
    }
    if (buffer_rows > WORLD_MAX_ROWS) {
        buffer_rows = WORLD_MAX_ROWS;
    }

    game = init_game();
    if (game == NULL) {
        endwin();
        return 1;
    }

    world_running = 1;
    timeout(speed_ms);

    event.type = EVENT_START;
    world_fill_event(&event, 0);
    clear_screen();
    result = world_event(&event, game);
    world_flush_to_curses();
    if (result != 0) {
        event.type = EVENT_END;
        world_fill_event(&event, 0);
        world_event(&event, game);
        destroy_game(game);
        endwin();
        return 0;
    }

    while (world_running) {
        clear_screen();
        ch = getch();
        world_fill_event(&event, ch);
        if (event.type == EVENT_RESIZE) {
            buffer_cols = COLS;
            buffer_rows = LINES;
            if (buffer_cols > WORLD_MAX_COLS) {
                buffer_cols = WORLD_MAX_COLS;
            }
            if (buffer_rows > WORLD_MAX_ROWS) {
                buffer_rows = WORLD_MAX_ROWS;
            }
        }
        if (event.type == EVENT_KEY && (event.key == 3 || event.key == 4)) {
            world_running = 0;
            break;
        }
        result = world_event(&event, game);
        world_flush_to_curses();
        if (result != 0) {
            break;
        }
        timeout(speed_ms);
    }

    event.type = EVENT_END;
    world_fill_event(&event, 0);
    world_event(&event, game);
    destroy_game(game);
    endwin();
    return 0;
}
