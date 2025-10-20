#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <wchar.h>
#include <time.h>

// Добавляем функцию создания файла настроек по умолчанию
void config_create_default_if_missing(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return; // Файл существует
    }
    
    // Создаем файл с настройками по умолчанию
    GameConfig default_config;
    config_set_defaults(&default_config);
    config_save(&default_config, filename);
}

void config_set_defaults(GameConfig* config) {
    if (!config) return;
    
    // Настройки по умолчанию
    config->settings.game_mode = MODE_CLASSIC;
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
        if (strcmp(key, "game_mode") == 0) {
            config->settings.game_mode = atoi(value);
        } else if (strcmp(key, "wall_collision") == 0) {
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
    fprintf(file, "# Режимы игры: 0=классика, 1=обрезка хвоста, 2=сквозь стены, 3=сквозь тело\n");
    fprintf(file, "game_mode=%d\n", config->settings.game_mode);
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

// НОВАЯ ФУНКЦИЯ: Загрузка таблицы рекордов из файла
int config_load_highscores(GameConfig* config, const char* filename) {
    if (!config) return 0;
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        return 0; // Файл не существует
    }
    
    char line[256];
    config->highscore_count = 0;
    
    while (fgets(line, sizeof(line), file) && config->highscore_count < 10) {
        // Удаляем символы перевода строки
        line[strcspn(line, "\r\n")] = '\0';
        
        // Пропускаем пустые строки и комментарии
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        
        HighScore* hs = &config->highscores[config->highscore_count];
        
        // Парсим строку в формате: имя:счёт:длина:время:timestamp:режим
        char* token = strtok(line, ":");
        if (token) {
            // Конвертируем имя из UTF-8 в wchar_t
            size_t len = mbstowcs(hs->player_name, token, sizeof(hs->player_name)/sizeof(wchar_t) - 1);
            if (len == (size_t)-1) {
                // Если конвертация не удалась, используем имя по умолчанию
                wcscpy(hs->player_name, L"Игрок");
            } else {
                hs->player_name[len] = L'\0';
            }
        }
        
        token = strtok(NULL, ":");
        if (token) hs->score = atoi(token);
        
        token = strtok(NULL, ":");
        if (token) hs->snake_length = atoi(token);
        
        token = strtok(NULL, ":");
        if (token) hs->game_time = atof(token);
        
        token = strtok(NULL, ":");
        if (token) hs->timestamp = (time_t)atol(token);
        
        token = strtok(NULL, ":");
        if (token) hs->game_mode = atoi(token);
        
        config->highscore_count++;
    }
    
    fclose(file);
    
    // Сортируем рекорды после загрузки
    config_sort_highscores(config);
    
    return 1;
}

// НОВАЯ ФУНКЦИЯ: Сохранение таблицы рекордов в файл
int config_save_highscores(const GameConfig* config, const char* filename) {
    if (!config) return 0;
    
    FILE* file = fopen(filename, "w");
    if (!file) {
        return 0;
    }
    
    fprintf(file, "# Таблица рекордов игры Змейка\n");
    fprintf(file, "# Формат: имя:счёт:длина_змейки:время_игры:timestamp:режим_игры\n");
    
    for (int i = 0; i < config->highscore_count; i++) {
        const HighScore* hs = &config->highscores[i];
        
        // Конвертируем имя из wchar_t в UTF-8
        char name_utf8[128];
        size_t len = wcstombs(name_utf8, hs->player_name, sizeof(name_utf8) - 1);
        if (len == (size_t)-1) {
            strcpy(name_utf8, "Игрок");
        } else {
            name_utf8[len] = '\0';
        }
        
        fprintf(file, "%s:%d:%d:%.2f:%ld:%d\n", 
                name_utf8, 
                hs->score, 
                hs->snake_length, 
                hs->game_time, 
                (long)hs->timestamp, 
                hs->game_mode);
    }
    
    fclose(file);
    return 1;
}

// НОВАЯ ФУНКЦИЯ: Проверка, является ли результат рекордом
int config_is_highscore(const GameConfig* config, int score) {
    if (!config) return 0;
    
    // Если таблица рекордов не заполнена, любой результат - рекорд
    if (config->highscore_count < 10) {
        return 1;
    }
    
    // Ищем наихудший рекорд
    int min_score = config->highscores[0].score;
    for (int i = 1; i < config->highscore_count; i++) {
        if (config->highscores[i].score < min_score) {
            min_score = config->highscores[i].score;
        }
    }
    
    return score > min_score;
}

// ОБНОВЛЯЕМ функцию config_add_highscore для проверки на дубликаты
int config_add_highscore(GameConfig* config, const HighScore* score) {
    if (!config || !score) {
        return 0;
    }
    
    // Проверяем, не является ли этот результат уже в таблице (по времени)
    for (int i = 0; i < config->highscore_count; i++) {
        if (config->highscores[i].timestamp == score->timestamp) {
            return 0; // Дубликат
        }
    }
    
    // Если таблица рекордов не заполнена, просто добавляем
    if (config->highscore_count < 10) {
        config->highscores[config->highscore_count] = *score;
        config->highscore_count++;
    } else {
        // Ищем наихудший рекорд
        int worst_index = 0;
        for (int i = 1; i < config->highscore_count; i++) {
            if (config->highscores[i].score < config->highscores[worst_index].score) {
                worst_index = i;
            }
        }
        
        // Заменяем наихудший рекорд, если новый лучше
        if (score->score > config->highscores[worst_index].score) {
            config->highscores[worst_index] = *score;
        } else {
            return 0; // Новый рекорд не достаточно высок
        }
    }
    
    // Сортируем рекорды
    config_sort_highscores(config);
    return 1;
}

void config_sort_highscores(GameConfig* config) {
    if (!config || config->highscore_count < 2) return;
    
    // Сортировка по очкам (по убыванию)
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

const wchar_t* config_get_mode_name(GameMode mode) {
    switch (mode) {
        case MODE_CLASSIC:      return L"Классика";
        case MODE_CUT_TAIL:     return L"Обрезка хвоста";
        case MODE_THROUGH_WALLS:return L"Сквозь стены";
        case MODE_THROUGH_BODY: return L"Сквозь тело";
        default:                return L"Неизвестно";
    }
}