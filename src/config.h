#ifndef CONFIG_H
#define CONFIG_H

#include "utils.h"

// Настройки игры
typedef struct {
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

// Запись рекорда - используем wchar_t для Unicode
typedef struct {
    wchar_t player_name[32];  // Теперь используем широкие символы
    int score;
    int snake_length;
    double game_time;
    time_t timestamp;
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
int config_add_highscore(GameConfig* config, const HighScore* score);
void config_sort_highscores(GameConfig* config);

#endif