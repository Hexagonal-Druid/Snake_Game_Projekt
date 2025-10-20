#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void config_set_defaults(GameConfig* config) {
    if (!config) return;
    
    // Настройки по умолчанию
    config->settings.wall_collision = COLLISION_TELEPORT;
    config->settings.body_collision = COLLISION_STOP;
    config->settings.initial_speed = 100000;
    config->settings.speed_increment = 5000;
    config->settings.max_apples = 1;
    config->settings.growth_per_apple = 1;
    config->settings.use_colors = 1;
    config->settings.animate_snake = 0;
    config->settings.double_buffering = 1;
    config->settings.game_width = 60;
    config->settings.info_width = 20;
    config->settings.total_height = 24;
    
    config->highscore_count = 0;
}

int config_load(GameConfig* config, const char* filename) {
    if (!config) return 0;
    
    // Устанавливаем значения по умолчанию
    config_set_defaults(config);
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        return 0; // Файл не существует, используем настройки по умолчанию
    }
    
    char line[256];
    int line_num = 0;
    
    while (fgets(line, sizeof(line), file)) {
        line_num++;
        
        // Удаляем символы перевода строки
        line[strcspn(line, "\r\n")] = '\0';
        
        // Пропускаем пустые строки и комментарии
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        
        // Парсим ключ=значение
        char* equals = strchr(line, '=');
        if (!equals) {
            continue; // Некорректная строка
        }
        
        *equals = '\0';
        char* key = line;
        char* value = equals + 1;
        
        // Убираем пробелы вокруг ключа и значения
        while (*key && isspace(*key)) key++;
        char* key_end = key + strlen(key) - 1;
        while (key_end > key && isspace(*key_end)) *key_end-- = '\0';
        
        while (*value && isspace(*value)) value++;
        char* value_end = value + strlen(value) - 1;
        while (value_end > value && isspace(*value_end)) *value_end-- = '\0';
        
        // Заполняем настройки
        if (strcmp(key, "wall_collision") == 0) {
            config->settings.wall_collision = atoi(value);
        } else if (strcmp(key, "body_collision") == 0) {
            config->settings.body_collision = atoi(value);
        } else if (strcmp(key, "initial_speed") == 0) {
            config->settings.initial_speed = atoi(value);
        } else if (strcmp(key, "speed_increment") == 0) {
            config->settings.speed_increment = atoi(value);
        } else if (strcmp(key, "max_apples") == 0) {
            config->settings.max_apples = atoi(value);
        } else if (strcmp(key, "growth_per_apple") == 0) {
            config->settings.growth_per_apple = atoi(value);
        } else if (strcmp(key, "use_colors") == 0) {
            config->settings.use_colors = atoi(value);
        } else if (strcmp(key, "animate_snake") == 0) {
            config->settings.animate_snake = atoi(value);
        } else if (strcmp(key, "double_buffering") == 0) {
            config->settings.double_buffering = atoi(value);
        } else if (strcmp(key, "game_width") == 0) {
            config->settings.game_width = atoi(value);
        } else if (strcmp(key, "info_width") == 0) {
            config->settings.info_width = atoi(value);
        } else if (strcmp(key, "total_height") == 0) {
            config->settings.total_height = atoi(value);
        }
    }
    
    fclose(file);
    return 1;
}

int config_save(const GameConfig* config, const char* filename) {
    if (!config) return 0;
    
    FILE* file = fopen(filename, "w");
    if (!file) {
        return 0;
    }
    
    fprintf(file, "# Настройки игры Змейка\n");
    fprintf(file, "# Поведение при столкновениях: 0=стоп, 1=телепорт, 2=обрезка, 3=прохождение\n");
    fprintf(file, "wall_collision=%d\n", config->settings.wall_collision);
    fprintf(file, "body_collision=%d\n", config->settings.body_collision);
    fprintf(file, "# Параметры сложности\n");
    fprintf(file, "initial_speed=%d\n", config->settings.initial_speed);
    fprintf(file, "speed_increment=%d\n", config->settings.speed_increment);
    fprintf(file, "max_apples=%d\n", config->settings.max_apples);
    fprintf(file, "growth_per_apple=%d\n", config->settings.growth_per_apple);
    fprintf(file, "# Графические настройки\n");
    fprintf(file, "use_colors=%d\n", config->settings.use_colors);
    fprintf(file, "animate_snake=%d\n", config->settings.animate_snake);
    fprintf(file, "double_buffering=%d\n", config->settings.double_buffering);
    fprintf(file, "# Размеры\n");
    fprintf(file, "game_width=%d\n", config->settings.game_width);
    fprintf(file, "info_width=%d\n", config->settings.info_width);
    fprintf(file, "total_height=%d\n", config->settings.total_height);
    
    fclose(file);
    return 1;
}

int config_add_highscore(GameConfig* config, const HighScore* score) {
    if (!config || !score || config->highscore_count >= 10) {
        return 0;
    }
    
    // Добавляем новый рекорд
    config->highscores[config->highscore_count] = *score;
    config->highscore_count++;
    
    // Сортируем рекорды
    config_sort_highscores(config);
    
    // Ограничиваем количество рекордов
    if (config->highscore_count > 10) {
        config->highscore_count = 10;
    }
    
    return 1;
}

void config_sort_highscores(GameConfig* config) {
    if (!config || config->highscore_count < 2) return;
    
    // Простая пузырьковая сортировка по очкам
    for (int i = 0; i < config->highscore_count - 1; i++) {
        for (int j = 0; j < config->highscore_count - i - 1; j++) {
            if (config->highscores[j].score < config->highscores[j + 1].score) {
                HighScore temp = config->highscores[j];
                config->highscores[j] = config->highscores[j + 1];
                config->highscores[j + 1] = temp;
            }
        }
    }
}