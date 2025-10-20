#ifndef CONFIG_H
#define CONFIG_H

#include "utils.h"

// Режимы игры
typedef enum {
    MODE_CLASSIC,      // Классическая змейка
    MODE_CUT_TAIL,     // С обрезкой хвоста
    MODE_THROUGH_WALLS,// Сквозь стены
    MODE_THROUGH_BODY  // Сквозь тело
} GameMode;

// Настройки игры
typedef struct {
    // Режим игры
    GameMode game_mode;
    
    // Поведение при столкновениях
    CollisionBehavior wall_collision;
    CollisionBehavior body_collision;
    
    // Параметры сложности
    int initial_speed;
    int speed_increment;
    int max_apples;
    int growth_per_apple;
    
    // Графические настройки
    int use_colors;
    int animate_snake;
    int double_buffering;
    
    // Размеры
    int game_width;
    int info_width;
    int total_height;
} GameSettings;

// Запись рекорда
typedef struct {
    wchar_t player_name[32];
    int score;
    int snake_length;
    double game_time;
    time_t timestamp;
    GameMode game_mode;
} HighScore;

// Конфигурация игры
typedef struct {
    GameSettings settings;
    HighScore highscores[10];
    int highscore_count;
} GameConfig;

// Функции работы с конфигурацией
int config_load(GameConfig* config, const char* filename);
int config_save(const GameConfig* config, const char* filename);
void config_set_defaults(GameConfig* config);
void config_create_default_if_missing(const char* filename);
int config_add_highscore(GameConfig* config, const HighScore* score);
void config_sort_highscores(GameConfig* config);
const wchar_t* config_get_mode_name(GameMode mode);

// Функции для работы с таблицей рекордов
int config_load_highscores(GameConfig* config, const char* filename);
int config_save_highscores(const GameConfig* config, const char* filename);
int config_is_highscore(const GameConfig* config, int score);

#endif