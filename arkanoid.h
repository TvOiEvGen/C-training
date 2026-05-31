#ifndef ARKANOID_H
#define ARKANOID_H

#include "config.h"
#include <stdbool.h>

#define MAX_BRICK_ROWS 6
#define MAX_BRICK_COLS 18
#define FIELD_LEFT 0
#define FIELD_TOP 4
#define BRICK_TOP (FIELD_TOP + 1)
#define MESSAGE_SIZE 64

#define BRICK_EMPTY 0
#define BRICK_NORMAL 1
#define BRICK_STRONG 2
#define BRICK_POWERUP 3

#define POWERUP_NONE 0
#define POWERUP_WIDE 1
#define POWERUP_SLOW 2
#define POWERUP_BLAST 3

#define PADDLE_WIDE_BONUS 2
#define PADDLE_WIDTH_CAP 14

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    bool active;
} Ball;

typedef struct {
    int rows;
    int cols;
    int paddle_x;
    int paddle_y;
    int paddle_width;
    int saved_paddle_width;
    Ball ball;
    bool game_over;
    bool won;
    bool second_chance_used;
    int brick_rows;
    int brick_cols;
    int bricks[MAX_BRICK_ROWS][MAX_BRICK_COLS];
    int bricks_remaining;
    int powerup_type;
    bool powerup_active;
    int powerup_x;
    int powerup_y;
    int powerup_origin_x;
    int powerup_origin_y;
    int powerup_timer;
    int slow_timer;
    char message[MESSAGE_SIZE];
    int score;
    int ticks_since_brick;
} GameState;

void arkanoid_init(GameState *state, const struct Settings *settings);
void arkanoid_move_paddle(GameState *state, int delta);
void arkanoid_launch_ball(GameState *state);
void arkanoid_update(GameState *state);
void arkanoid_second_chance(GameState *state);
void arkanoid_render(const GameState *state, const struct Settings *settings);
void arkanoid_render_menu(int selected);
void arkanoid_render_settings(int selected, const struct Settings *settings);
int arkanoid_get_delay_ms(int speed, bool slow);
void arkanoid_cheat_win(GameState *state);
void arkanoid_cheat_destroy_random_brick(GameState *state);
void arkanoid_cheat_random_powerup(GameState *state);

#endif
