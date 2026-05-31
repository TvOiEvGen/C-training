#include "arkanoid.h"
#include "config.h"
#include "tictactoe.h"
#include "world.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct GameApp {
    enum AppMode mode;
    int menu_selected;
    int settings_selected;
    int settings_type;
    int quit;
    struct Settings settings;
    GameState arkanoid;
    struct TttState ttt;
    char quiz_question[32];
    char quiz_input[16];
    int quiz_answer;
    int quiz_active;
    time_t quiz_deadline;
    int win_pause;
};

static int key_down(int key) {
    return key == 's' || key == 'S';
}

static int key_up(int key) {
    return key == 'w' || key == 'W';
}

static int key_confirm(int key) {
    return key == 'e' || key == 'E' || key == ' ';
}

static int key_backspace(int key) {
    if (key == '\b' || key == 127) {
        return 1;
    }
    if (key == KEY_BACKSPACE) {
        return 1;
    }
    return 0;
}

static void generate_quiz_question(char *buffer, int *answer) {
    int option = rand() % 3;
    int a;
    int b;
    if (option == 0) {
        a = 10 + rand() % 90;
        b = 10 + rand() % 90;
        *answer = a + b;
        snprintf(buffer, 32, "%d + %d = ?", a, b);
    } else if (option == 1) {
        a = 12 + rand() % 8;
        b = 2 + rand() % 8;
        *answer = a * b;
        snprintf(buffer, 32, "%d * %d = ?", a, b);
    } else {
        a = 20 + rand() % 60;
        b = 1 + rand() % 19;
        *answer = a - b;
        snprintf(buffer, 32, "%d - %d = ?", a, b);
    }
}

static void render_quiz(struct GameApp *app) {
    char answer_line[40];
    char timer_line[40];
    int remaining = (int)(app->quiz_deadline - time(NULL));
    if (remaining < 0) {
        remaining = 0;
    }
    set_message("QUIZ CHALLENGE", 0, 0);
    set_message("Answer: digits, Backspace = fix, Enter = OK, Q = menu", 0, 1);
    set_message(app->quiz_question, 0, 3);
    snprintf(answer_line, sizeof(answer_line), "Your answer: %s", app->quiz_input);
    set_message(answer_line, 0, 4);
    snprintf(timer_line, sizeof(timer_line), "Time left: %d sec", remaining);
    set_message(timer_line, 0, 5);
}

static void start_quiz(struct GameApp *app) {
    generate_quiz_question(app->quiz_question, &app->quiz_answer);
    app->quiz_input[0] = '\0';
    app->quiz_deadline = time(NULL) + 10;
    app->quiz_active = 1;
    app->mode = MODE_QUIZ;
}

static void apply_quiz_answer(struct GameApp *app) {
    int answer = atoi(app->quiz_input);
    if (answer == app->quiz_answer) {
        app->arkanoid.game_over = 0;
        app->arkanoid.won = 0;
        app->quiz_active = 0;
        app->mode = MODE_GAME;
        arkanoid_second_chance(&app->arkanoid);
    } else {
        app->quiz_active = 0;
        app->mode = MODE_MENU;
    }
}

static int handle_menu_key(struct GameApp *app, int key) {
    if (key == 'q' || key == 'Q') {
        app->quit = 1;
        return 1;
    }
    if (key_down(key)) {
        app->menu_selected = (app->menu_selected + 1) % 5;
    } else if (key_up(key)) {
        app->menu_selected = (app->menu_selected + 4) % 5;
    } else if (key_confirm(key)) {
        if (app->menu_selected == 0) {
            arkanoid_init(&app->arkanoid, &app->settings);
            app->mode = MODE_GAME;
            app->quiz_active = 0;
            app->win_pause = 0;
        } else if (app->menu_selected == 1) {
            ttt_init(&app->ttt, &app->settings);
            app->mode = MODE_TTT;
        } else if (app->menu_selected == 2) {
            app->mode = MODE_SETTINGS;
            app->settings_type = 0;
            app->settings_selected = 0;
        } else if (app->menu_selected == 3) {
            app->mode = MODE_SETTINGS;
            app->settings_type = 1;
            app->settings_selected = 0;
        } else {
            app->quit = 1;
            return 1;
        }
    }
    return 0;
}

static void handle_settings_key(struct GameApp *app, int key) {
    int count;
    if (key == 'q' || key == 'Q') {
        app->mode = MODE_MENU;
        return;
    }
    count = settings_menu_count(app->settings_type);
    if (key_down(key)) {
        app->settings_selected = (app->settings_selected + 1) % count;
    } else if (key_up(key)) {
        app->settings_selected = (app->settings_selected + count - 1) % count;
    } else if (key == 'a' || key == 'A') {
        settings_apply(&app->settings, app->settings_type, app->settings_selected, -1);
    } else if (key == 'd' || key == 'D') {
        settings_apply(&app->settings, app->settings_type, app->settings_selected, 1);
    } else if (key_confirm(key) && settings_is_back(app->settings_type, app->settings_selected)) {
        app->mode = MODE_MENU;
    }
}

static void handle_game_key(struct GameApp *app, int key) {
    if (key == 'q' || key == 'Q') {
        app->arkanoid.game_over = 0;
        app->quiz_active = 0;
        app->mode = MODE_MENU;
        return;
    }
    if (key == 'v' || key == 'V') {
        arkanoid_cheat_win(&app->arkanoid);
        return;
    }
    if (key == 'p' || key == 'P') {
        arkanoid_cheat_random_powerup(&app->arkanoid);
        return;
    }
    if (key == 'b' || key == 'B') {
        arkanoid_cheat_destroy_random_brick(&app->arkanoid);
        return;
    }
    if (key == 'a' || key == 'A') {
        arkanoid_move_paddle(&app->arkanoid, -4);
    } else if (key == 'd' || key == 'D') {
        arkanoid_move_paddle(&app->arkanoid, 4);
    } else if (key == ' ') {
        arkanoid_launch_ball(&app->arkanoid);
    }
}

static void handle_quiz_key(struct GameApp *app, int key) {
    int len;
    if (key == 'q' || key == 'Q') {
        app->quiz_active = 0;
        app->arkanoid.game_over = 0;
        app->mode = MODE_MENU;
        return;
    }
    if (key_backspace(key)) {
        len = (int)strlen(app->quiz_input);
        if (len > 0) {
            app->quiz_input[len - 1] = '\0';
        }
        return;
    }
    if (key == '\n' || key == '\r') {
        if (app->quiz_input[0] != '\0') {
            apply_quiz_answer(app);
        }
        return;
    }
    if (key >= '0' && key <= '9') {
        len = (int)strlen(app->quiz_input);
        if (len < (int)sizeof(app->quiz_input) - 1) {
            app->quiz_input[len] = (char)key;
            app->quiz_input[len + 1] = '\0';
        }
    }
}

static void handle_ttt_key(struct GameApp *app, int key) {
    if (key == 'q' || key == 'Q') {
        app->mode = MODE_MENU;
        return;
    }
    if (app->ttt.finished) {
        app->mode = MODE_MENU;
        return;
    }
    ttt_handle_key(&app->ttt, key);
    if (app->ttt.finished) {
        game_speed(1200);
    }
}

static void render_app(struct GameApp *app) {
    int slow_ball;
    switch (app->mode) {
        case MODE_MENU:
            arkanoid_render_menu(app->menu_selected);
            game_speed(70);
            break;
        case MODE_SETTINGS:
            if (app->settings_type == 0) {
                arkanoid_render_settings(app->settings_selected, &app->settings);
            } else {
                ttt_render_settings(app->settings_selected, &app->settings);
            }
            game_speed(70);
            break;
        case MODE_QUIZ:
            render_quiz(app);
            game_speed(100);
            break;
        case MODE_TTT:
            ttt_render_board(&app->ttt, &app->settings);
            game_speed(70);
            break;
        case MODE_GAME:
            if (app->arkanoid.game_over && !app->arkanoid.won && !app->arkanoid.second_chance_used &&
                !app->quiz_active) {
                start_quiz(app);
                break;
            }
            arkanoid_render(&app->arkanoid, &app->settings);
            if (app->arkanoid.game_over && app->arkanoid.won) {
                if (app->win_pause < 8) {
                    app->win_pause = app->win_pause + 1;
                    game_speed(200);
                } else {
                    app->win_pause = 0;
                    app->mode = MODE_MENU;
                    app->menu_selected = 0;
                    game_speed(70);
                }
            } else {
                slow_ball = 0;
                if (app->arkanoid.slow_timer > 0) {
                    slow_ball = 1;
                }
                game_speed(arkanoid_get_delay_ms(app->settings.speed, slow_ball));
            }
            break;
        default:
            break;
    }
}

static void process_key(struct GameApp *app, int key) {
    switch (app->mode) {
        case MODE_SETTINGS:
            handle_settings_key(app, key);
            break;
        case MODE_GAME:
            if (app->arkanoid.game_over && app->arkanoid.won) {
                if (key != 0) {
                    app->mode = MODE_MENU;
                }
            } else if (!app->arkanoid.game_over) {
                if (key != 0) {
                    handle_game_key(app, key);
                }
            } else if (app->arkanoid.second_chance_used && key != 0) {
                app->mode = MODE_MENU;
            }
            break;
        case MODE_QUIZ:
            if (key != 0) {
                handle_quiz_key(app, key);
            }
            break;
        case MODE_TTT:
            if (key != 0) {
                handle_ttt_key(app, key);
            }
            break;
        default:
            break;
    }
}

static int game_world_event(struct event *event, void *game) {
    struct GameApp *app = (struct GameApp *)game;
    int key = 0;
    int remaining;
    int result;

    if (event->type == EVENT_END) {
        return 0;
    }
    if (event->type == EVENT_KEY) {
        key = event->key;
    }
    if (app->quit) {
        return 1;
    }

    if (app->mode == MODE_QUIZ) {
        remaining = (int)(app->quiz_deadline - time(NULL));
        if (remaining <= 0) {
            app->quiz_active = 0;
            app->arkanoid.game_over = 0;
            app->mode = MODE_MENU;
        }
    }

    if (key != 0) {
        if (app->mode == MODE_MENU) {
            if (handle_menu_key(app, key)) {
                return 1;
            }
        } else {
            process_key(app, key);
        }
    }

    if (app->mode == MODE_GAME && event->type == EVENT_TIMEOUT && !app->arkanoid.game_over) {
        arkanoid_update(&app->arkanoid);
    }

    render_app(app);
    if (app->quit) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

static void *init_game(void) {
    struct GameApp *app = (struct GameApp *)calloc(1, sizeof(struct GameApp));
    if (app == NULL) {
        return NULL;
    }
    app->mode = MODE_MENU;
    settings_init_defaults(&app->settings);
    srand((unsigned)time(NULL));
    return app;
}

static void destroy_game(void *game) {
    free(game);
}

int main(void) {
    return start_world(init_game, game_world_event, destroy_game);
}
