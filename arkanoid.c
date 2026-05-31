#include "arkanoid.h"
#include <stdlib.h>
#include <string.h>

static int rand_plus_minus(void) {
    if (rand() % 2 == 0) {
        return -1;
    }
    return 1;
}

static void state_set_message(GameState *state, const char *message) {
    if (state == NULL || message == NULL) {
        return;
    }
    strncpy(state->message, message, MESSAGE_SIZE - 1);
    state->message[MESSAGE_SIZE - 1] = '\0';
}

static void reset_ball(GameState *state) {
    state->ball.active = false;
    state->ball.x = state->paddle_x + state->paddle_width / 2;
    state->ball.y = state->paddle_y - 1;
    state->ball.dx = rand_plus_minus();
    state->ball.dy = -1;
}

static void ball_normalize_dir(GameState *state) {
    if (state->ball.dx > 1) {
        state->ball.dx = 1;
    }
    if (state->ball.dx < -1) {
        state->ball.dx = -1;
    }
    if (state->ball.dy > 1) {
        state->ball.dy = 1;
    }
    if (state->ball.dy < -1) {
        state->ball.dy = -1;
    }
    if (state->ball.dx == 0 && state->ball.dy == 0) {
        state->ball.dx = 1;
        state->ball.dy = -1;
    }
}

static void ball_reflect_paddle(GameState *state, int hit_x) {
    int rel;
    int w;
    int zone;

    rel = hit_x - state->paddle_x;
    w = state->paddle_width;
    if (w < 1) {
        w = 1;
    }
    zone = (rel * 5) / w;
    if (zone < 0) {
        zone = 0;
    }
    if (zone > 4) {
        zone = 4;
    }
    if (zone <= 1) {
        state->ball.dx = -1;
    } else if (zone >= 3) {
        state->ball.dx = 1;
    } else {
        state->ball.dx = rand_plus_minus();
    }
    state->ball.dy = -1;
    ball_normalize_dir(state);
    state->ticks_since_brick = 0;
}

static void ball_maybe_unstick(GameState *state) {
    if (state->bricks_remaining == 0 || !state->ball.active) {
        return;
    }
    state->ticks_since_brick = state->ticks_since_brick + 1;
    if (state->bricks_remaining > 12) {
        return;
    }
    if (state->ticks_since_brick < 100) {
        return;
    }
    state->ticks_since_brick = 0;
    state->ball.dx = rand_plus_minus();
    state->ball.dy = rand_plus_minus();
    if (state->ball.dy > 0 && state->ball.y > state->paddle_y - 4) {
        state->ball.dy = -1;
    }
    ball_normalize_dir(state);
    state_set_message(state, "Ball angle adjusted.");
}

static int get_brick_start_x(const GameState *state);

static void init_bricks(GameState *state, const struct Settings *settings) {
    state->bricks_remaining = 0;
    for (int r = 0; r < state->brick_rows; r++) {
        for (int c = 0; c < state->brick_cols; c++) {
            int brick_type = BRICK_NORMAL;
            if (settings->random_levels != 0) {
                int chance = rand() % 10;
                if (chance < 2) {
                    brick_type = BRICK_EMPTY;
                } else if (chance < 6) {
                    brick_type = BRICK_NORMAL;
                } else if (chance < 8) {
                    brick_type = BRICK_STRONG;
                } else {
                    if (settings->powerups != 0) {
                        brick_type = BRICK_POWERUP;
                    } else {
                        brick_type = BRICK_NORMAL;
                    }
                }
            } else {
                if (settings->powerups != 0 && (r + c) % 6 == 0) {
                    brick_type = BRICK_POWERUP;
                } else if (r == 0 && (c % 3) == 0) {
                    brick_type = BRICK_STRONG;
                } else {
                    brick_type = BRICK_NORMAL;
                }
            }
            state->bricks[r][c] = brick_type;
            if (brick_type != BRICK_EMPTY) {
                state->bricks_remaining = state->bricks_remaining + 1;
            }
        }
    }
}

static int brick_col_from_x(int x) {
    int offset = x - (FIELD_LEFT + 1);
    if (offset < 0) {
        return -1;
    }
    return offset / 2;
}

static void blast_destroy_cell(GameState *state, int row, int col) {
    int brick_type;

    if (row < 0 || row >= state->brick_rows || col < 0 || col >= state->brick_cols) {
        return;
    }
    brick_type = state->bricks[row][col];
    if (brick_type == BRICK_EMPTY || brick_type == BRICK_POWERUP) {
        return;
    }
    if (brick_type == BRICK_STRONG) {
        state->bricks[row][col] = BRICK_EMPTY;
        state->bricks_remaining = state->bricks_remaining - 1;
        state->score = state->score + 15;
    } else {
        state->bricks[row][col] = BRICK_EMPTY;
        state->bricks_remaining = state->bricks_remaining - 1;
        state->score = state->score + 10;
    }
    state->ticks_since_brick = 0;
}

static void blast_nearby_bricks(GameState *state, int center_x, int center_y) {
    int center_row;
    int center_col;
    int dr;
    int dc;

    if (center_y < BRICK_TOP || center_y >= BRICK_TOP + state->brick_rows) {
        return;
    }
    center_row = center_y - BRICK_TOP;
    center_col = brick_col_from_x(center_x);
    if (center_col < 0) {
        return;
    }

    for (dr = -1; dr <= 1; dr++) {
        for (dc = -1; dc <= 1; dc++) {
            blast_destroy_cell(state, center_row + dr, center_col + dc);
        }
    }
}

static void spawn_powerup(GameState *state, int x, int y) {
    if (state->powerup_active) {
        return;
    }
    state->powerup_active = true;
    state->powerup_x = x;
    state->powerup_y = y;
    state->powerup_origin_x = x;
    state->powerup_origin_y = y;
    int chance = rand() % 3;
    if (chance == 0) {
        state->powerup_type = POWERUP_WIDE;
    } else if (chance == 1) {
        state->powerup_type = POWERUP_SLOW;
    } else {
        state->powerup_type = POWERUP_BLAST;
    }
}

static int paddle_width_cap(const GameState *state) {
    int cap;
    cap = state->cols - FIELD_LEFT - 3;
    if (cap > PADDLE_WIDTH_CAP) {
        cap = PADDLE_WIDTH_CAP;
    }
    if (cap < 8) {
        cap = 8;
    }
    return cap;
}

static void paddle_clamp_x(GameState *state) {
    int field_right = state->cols - 1;
    if (state->paddle_x < FIELD_LEFT + 1) {
        state->paddle_x = FIELD_LEFT + 1;
    }
    if (state->paddle_x > field_right - state->paddle_width) {
        state->paddle_x = field_right - state->paddle_width;
    }
}

static void apply_wide_paddle(GameState *state) {
    int cap;
    int new_width;

    cap = paddle_width_cap(state);
    new_width = state->paddle_width + PADDLE_WIDE_BONUS;
    if (new_width > cap) {
        new_width = cap;
    }
    if (new_width <= state->paddle_width) {
        state->slow_timer = 120;
        state_set_message(state, "Max width! Slow ball instead.");
        return;
    }
    state->saved_paddle_width = state->paddle_width;
    state->paddle_width = new_width;
    state->powerup_timer = 120;
    paddle_clamp_x(state);
    state_set_message(state, "Power-up: wider paddle!");
}

static void apply_powerup(GameState *state) {
    if (state->powerup_type == POWERUP_WIDE) {
        apply_wide_paddle(state);
    } else if (state->powerup_type == POWERUP_SLOW) {
        state->slow_timer = 120;
        state_set_message(state, "Power-up: slow ball!");
    } else if (state->powerup_type == POWERUP_BLAST) {
        blast_nearby_bricks(state, state->powerup_origin_x, state->powerup_origin_y);
        state_set_message(state, "Power-up: blast! Nearby bricks destroyed.");
    }
    state->powerup_active = false;
    state->powerup_type = POWERUP_NONE;
}

static void update_powerup(GameState *state) {
    if (state->powerup_active) {
        state->powerup_y = state->powerup_y + 1;
        if (state->powerup_y >= state->rows) {
            state->powerup_active = false;
        } else if (state->powerup_y == state->paddle_y) {
            if (state->powerup_x >= state->paddle_x && state->powerup_x < state->paddle_x + state->paddle_width) {
                apply_powerup(state);
            }
        }
    }
    if (state->powerup_timer > 0) {
        state->powerup_timer = state->powerup_timer - 1;
        if (state->powerup_timer == 0 && state->saved_paddle_width > 0) {
            state->paddle_width = state->saved_paddle_width;
            state->saved_paddle_width = 0;
            paddle_clamp_x(state);
            state_set_message(state, "Paddle returned to normal.");
        }
    }
    if (state->slow_timer > 0) {
        state->slow_timer = state->slow_timer - 1;
    }
}

static int get_brick_start_x(const GameState *state) {
    (void)state;
    return FIELD_LEFT + 1;
}

static bool is_brick_at(const GameState *state, int x, int y) {
    if (y < BRICK_TOP || y >= BRICK_TOP + state->brick_rows) {
        return false;
    }
    int row = y - BRICK_TOP;
    int start_x = get_brick_start_x(state);
    int offset = x - start_x;
    if (offset < 0) {
        return false;
    }
    int col = offset / 2;
    int pos = offset % 2;
    if (col < 0 || col >= state->brick_cols || pos >= 2) {
        return false;
    }
    return state->bricks[row][col] != BRICK_EMPTY;
}

static void destroy_brick(GameState *state, int x, int y) {
    int row = y - BRICK_TOP;
    int start_x = get_brick_start_x(state);
    int offset = x - start_x;
    if (offset < 0) {
        return;
    }
    int col = offset / 2;
    int pos = offset % 2;
    if (row < 0 || row >= state->brick_rows || col < 0 || col >= state->brick_cols || pos >= 2) {
        return;
    }
    int brick_type = state->bricks[row][col];
    if (brick_type == BRICK_STRONG) {
        state->bricks[row][col] = BRICK_NORMAL;
        state->score = state->score + 15;
        state_set_message(state, "Strong brick cracked!");
        state->ticks_since_brick = 0;
        return;
    }
    if (brick_type == BRICK_POWERUP) {
        state->bricks[row][col] = BRICK_EMPTY;
        state->bricks_remaining = state->bricks_remaining - 1;
        state->score = state->score + 20;
        state_set_message(state, "Power-up brick!");
        spawn_powerup(state, x, y);
        state->ticks_since_brick = 0;
        return;
    }
    if (brick_type == BRICK_NORMAL) {
        state->bricks[row][col] = BRICK_EMPTY;
        state->bricks_remaining = state->bricks_remaining - 1;
        state->score = state->score + 10;
        state_set_message(state, "Brick broken!");
    }
    state->ticks_since_brick = 0;
}

static void update_ball(GameState *state) {
    if (!state->ball.active || state->game_over) {
        return;
    }
    ball_maybe_unstick(state);
    ball_normalize_dir(state);
    int old_x = state->ball.x;
    int old_y = state->ball.y;
    int next_x = old_x + state->ball.dx;
    int next_y = old_y + state->ball.dy;

    bool collided = false;

    if (is_brick_at(state, next_x, old_y)) {
        destroy_brick(state, next_x, old_y);
        state->ball.dx = -state->ball.dx;
        next_x = old_x + state->ball.dx;
        collided = true;
    }

    if (is_brick_at(state, old_x, next_y)) {
        destroy_brick(state, old_x, next_y);
        state->ball.dy = -state->ball.dy;
        next_y = old_y + state->ball.dy;
        collided = true;
    }

    if (!collided && is_brick_at(state, next_x, next_y)) {
        destroy_brick(state, next_x, next_y);
        state->ball.dx = -state->ball.dx;
        state->ball.dy = -state->ball.dy;
        next_x = old_x + state->ball.dx;
        next_y = old_y + state->ball.dy;
        collided = true;
    }

    if (collided) {
        state->ball.x = next_x;
        state->ball.y = next_y;
        return;
    }

    int field_right = state->cols - 1;
    if (next_x <= FIELD_LEFT) {
        next_x = FIELD_LEFT + 1;
        state->ball.dx = -state->ball.dx;
    } else if (next_x >= field_right) {
        next_x = field_right - 1;
        state->ball.dx = -state->ball.dx;
    }
    if (next_y < FIELD_TOP + 1) {
        next_y = FIELD_TOP + 1;
        state->ball.dy = -state->ball.dy;
    }
    if (next_y == state->paddle_y) {
        if (next_x >= state->paddle_x && next_x < state->paddle_x + state->paddle_width) {
            ball_reflect_paddle(state, next_x);
            next_y = state->paddle_y - 1;
            next_x = old_x + state->ball.dx;
            if (next_x <= FIELD_LEFT) {
                next_x = FIELD_LEFT + 1;
                state->ball.dx = 1;
            } else if (next_x >= field_right) {
                next_x = field_right - 1;
                state->ball.dx = -1;
            }
        }
    }
    if (next_y >= state->rows) {
        state->game_over = true;
        if (state->second_chance_used) {
            state_set_message(state, "You lost and second chance was used. Press Q for menu.");
        } else {
            state_set_message(state, "You lost! Answer to continue or Q for menu.");
        }
        return;
    }
    state->ball.x = next_x;
    state->ball.y = next_y;
    if (state->bricks_remaining == 0) {
        state->won = true;
        state->game_over = true;
        state_set_message(state, "You won! Press Q to exit.");
    }
}

void arkanoid_init(GameState *state, const struct Settings *settings) {
    static const int rows_by_size[3] = {18, 20, 22};
    static const int cols_by_size[3] = {32, 34, 36};
    static const int brick_rows_by_size[3] = {4, 5, 6};
    int index = settings->field_size;
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    memset(state, 0, sizeof(*state));
    state->rows = rows_by_size[index];
    state->cols = cols_by_size[index];
    state->brick_rows = brick_rows_by_size[index];
    state->brick_cols = (state->cols - 2) / 2;
    state->paddle_width = settings->paddle_width;
    state->paddle_y = state->rows - 2;
    state->paddle_x = (state->cols - state->paddle_width) / 2;
    init_bricks(state, settings);
    state->powerup_active = false;
    state->powerup_type = POWERUP_NONE;
    state->powerup_timer = 0;
    state->slow_timer = 0;
    state->saved_paddle_width = 0;
    state->game_over = false;
    state->won = false;
    state->second_chance_used = false;
    state->score = 0;
    state->ticks_since_brick = 0;
    state_set_message(state, "A/D = move, SPACE = launch, Q = quit");
    reset_ball(state);
}

void arkanoid_move_paddle(GameState *state, int delta) {
    int next = state->paddle_x + delta;
    int field_right = state->cols - 1;
    if (next < FIELD_LEFT + 1) {
        next = FIELD_LEFT + 1;
    } else if (next > field_right - state->paddle_width) {
        next = field_right - state->paddle_width;
    }
    state->paddle_x = next;
    if (!state->ball.active) {
        state->ball.x = state->paddle_x + state->paddle_width / 2;
    }
}

void arkanoid_launch_ball(GameState *state) {
    if (!state->ball.active) {
        state->ball.dx = rand_plus_minus();
        state->ball.dy = -1;
        state->ticks_since_brick = 0;
        state->ball.active = true;
        state_set_message(state, "Ball launched!");
    }
}

void arkanoid_update(GameState *state) {
    if (state->game_over) {
        return;
    }
    update_powerup(state);
    if (!state->ball.active) {
        state->ball.x = state->paddle_x + state->paddle_width / 2;
    }
    update_ball(state);
}

void arkanoid_second_chance(GameState *state) {
    if (state == NULL) {
        return;
    }
    state->second_chance_used = true;
    state->game_over = false;
    state->won = false;
    state->ball.active = false;
    reset_ball(state);
    state_set_message(state, "Second chance activated! Press SPACE to launch.");
}

void arkanoid_cheat_win(GameState *state) {
    int r;
    int c;
    if (state == NULL) {
        return;
    }
    for (r = 0; r < state->brick_rows; r++) {
        for (c = 0; c < state->brick_cols; c++) {
            if (state->bricks[r][c] != BRICK_EMPTY) {
                state->bricks[r][c] = BRICK_EMPTY;
            }
        }
    }
    state->bricks_remaining = 0;
    state->won = true;
    state->game_over = true;
    state_set_message(state, "Cheat: instant win!");
}

void arkanoid_cheat_destroy_random_brick(GameState *state) {
    int rows[ MAX_BRICK_ROWS * MAX_BRICK_COLS ];
    int cols[ MAX_BRICK_ROWS * MAX_BRICK_COLS ];
    int count;
    int pick;
    int r;
    int c;
    int brick_type;

    if (state == NULL || state->game_over) {
        return;
    }
    count = 0;
    for (r = 0; r < state->brick_rows; r++) {
        for (c = 0; c < state->brick_cols; c++) {
            if (state->bricks[r][c] != BRICK_EMPTY) {
                rows[count] = r;
                cols[count] = c;
                count++;
            }
        }
    }
    if (count == 0) {
        state_set_message(state, "Cheat: no bricks left.");
        return;
    }
    pick = rand() % count;
    r = rows[pick];
    c = cols[pick];
    brick_type = state->bricks[r][c];
    state->bricks[r][c] = BRICK_EMPTY;
    state->bricks_remaining = state->bricks_remaining - 1;
    state->ticks_since_brick = 0;
    if (brick_type == BRICK_STRONG) {
        state->score = state->score + 15;
    } else if (brick_type == BRICK_POWERUP) {
        state->score = state->score + 20;
    } else {
        state->score = state->score + 10;
    }
    if (state->bricks_remaining == 0) {
        state->won = true;
        state->game_over = true;
        state_set_message(state, "Cheat: last brick — you win!");
    } else {
        state_set_message(state, "Cheat: random brick destroyed.");
    }
}

void arkanoid_cheat_random_powerup(GameState *state) {
    int pick;
    if (state == NULL) {
        return;
    }
    pick = rand() % 3;
    if (pick == 0) {
        state->powerup_type = POWERUP_WIDE;
    } else if (pick == 1) {
        state->powerup_type = POWERUP_SLOW;
    } else {
        state->powerup_type = POWERUP_BLAST;
    }
    state->powerup_origin_x = get_brick_start_x(state) + (state->brick_cols / 2) * 2;
    state->powerup_origin_y = BRICK_TOP + state->brick_rows / 2;
    apply_powerup(state);
}

int arkanoid_get_delay_ms(int speed, bool slow) {
    int base;
    if (speed == 0) {
        base = 120;
    } else if (speed == 1) {
        base = 90;
    } else {
        base = 60;
    }
    if (slow) {
        base = base + 40;
    }
    return base;
}
