#ifndef CONFIG_H
#define CONFIG_H

#define COLOR_OPTION_BLACK 0
#define COLOR_OPTION_RED 1
#define COLOR_OPTION_GREEN 2
#define COLOR_OPTION_YELLOW 3
#define COLOR_OPTION_BLUE 4
#define COLOR_OPTION_MAGENTA 5
#define COLOR_OPTION_CYAN 6
#define COLOR_OPTION_WHITE 7

enum AppMode {
    MODE_MENU,
    MODE_SETTINGS,
    MODE_GAME,
    MODE_QUIZ,
    MODE_TTT
};

struct Settings {
    int field_size;
    int speed;
    int paddle_width;
    int powerups;
    int random_levels;
    int ttt_size;
    int arkanoid_field_color;
    int arkanoid_ball_color;
    int arkanoid_brick_color;
    int arkanoid_strong_brick_color;
    int arkanoid_paddle_color;
    int ttt_x_color;
    int ttt_o_color;
    int ttt_field_color;
};

void settings_init_defaults(struct Settings *s);
short config_to_curses_color(int option);
const char *color_option_name(int option);
int settings_menu_count(int settings_type);
int settings_is_back(int settings_type, int selected);
void settings_apply(struct Settings *s, int settings_type, int selected, int direction);

#endif
