#include "game.h"
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <wchar.h>
#include <string.h>

// Глобальные константы
const wchar_t* APPLE_SYMBOL = L"🍎";

// УДАЛЯЕМ функцию game_apply_mode_settings - она перезаписывает настройки из файла
/*
static void game_apply_mode_settings(GameState* game) {
    switch (game->config.settings.game_mode) {
        case MODE_CLASSIC:
            game->config.settings.wall_collision = COLLISION_TELEPORT;
            game->config.settings.body_collision = COLLISION_STOP;
            break;
        case MODE_CUT_TAIL:
            game->config.settings.wall_collision = COLLISION_TELEPORT;
            game->config.settings.body_collision = COLLISION_CUT;
            break;
        case MODE_THROUGH_WALLS:
            game->config.settings.wall_collision = COLLISION_PASS;
            game->config.settings.body_collision = COLLISION_STOP;
            break;
        case MODE_THROUGH_BODY:
            game->config.settings.wall_collision = COLLISION_TELEPORT;
            game->config.settings.body_collision = COLLISION_PASS;
            break;
    }
}
*/

GameState* game_create(void) {
    GameState* game = malloc(sizeof(GameState));
    if (!game) return NULL;
    
    // Инициализация нулями
    *game = (GameState){0};
    
    // Создаем файл настроек по умолчанию, если он не существует
    config_create_default_if_missing("settings.cfg");
    
    // Загрузка конфигурации
    config_load(&game->config, "settings.cfg");
    
    // УДАЛЯЕМ этот вызов - он перезаписывает настройки из файла
    // game_apply_mode_settings(game);
    
    // Применяем настройки из конфигурации
    game->info_width = game->config.settings.info_width;
    game->speed = game->config.settings.initial_speed;
    
    return game;
}

void game_destroy(GameState* game) {
    if (game) {
        if (game->snake) {
            snake_destroy(game->snake);
        }
        if (game->apples) {
            free(game->apples);
        }
        game_free_grid(game);
        if (game->game_win) {
            delwin(game->game_win);
        }
        if (game->info_win) {
            delwin(game->info_win);
        }
        free(game);
    }
}

void game_init_sizes(GameState* game) {
    if (!game) return;
    
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    
    game->total_width = max_x;
    // Используем настройки из конфигурации, но адаптируем под размер терминала
    game->game_width = max_x < 80 ? max_x : max_x - game->info_width;
    game->game_height = max_y;
}

void game_init_colors(void) {
    start_color();
    for (int i = 1; i <= 8; i++) init_pair(i, i, COLOR_BLACK);
    init_pair(9, COLOR_WHITE, COLOR_BLUE);
    init_pair(10, COLOR_GREEN, COLOR_BLACK);
}

void game_init_grid(GameState* game) {
    if (!game) return;
    
    game->game_grid = malloc(game->game_height * sizeof(CellBuffer*));
    for (int y = 0; y < game->game_height; y++) {
        game->game_grid[y] = calloc(game->game_width, sizeof(CellBuffer));
    }
}

void game_free_grid(GameState* game) {
    if (game && game->game_grid) {
        for (int y = 0; y < game->game_height; y++) {
            free(game->game_grid[y]);
        }
        free(game->game_grid);
        game->game_grid = NULL;
    }
}

void game_generate_apples(GameState* game) {
    if (!game) return;
    
    while (game->apple_count < game->config.settings.max_apples) {
        Position new_apple;
        int valid = 0;
        int attempts = 0;
        
        while (!valid && attempts++ < 100) {
            new_apple.x = rand() % (game->game_width - 1);
            new_apple.y = rand() % game->game_height;
            
            valid = 1;
            
            // Проверка, что яблоко не на змейке
            if (snake_check_collision(game->snake, new_apple.x, new_apple.y) ||
                snake_check_collision(game->snake, new_apple.x + 1, new_apple.y)) {
                valid = 0;
                continue;
            }
            
            // Проверка, что яблоко не на другом яблоке
            for (int i = 0; i < game->apple_count; i++) {
                if ((new_apple.x == game->apples[i].x || new_apple.x == game->apples[i].x + 1) &&
                    new_apple.y == game->apples[i].y) {
                    valid = 0;
                    break;
                }
            }
        }
        
        if (valid) {
            // Выделяем память для нового яблока
            Position* new_apples = realloc(game->apples, (game->apple_count + 1) * sizeof(Position));
            if (new_apples) {
                game->apples = new_apples;
                game->apples[game->apple_count] = new_apple;
                game->apple_count++;
            }
        } else {
            break; // Не удалось найти валидную позицию
        }
    }
}

void game_handle_input(GameState* game) {
    if (!game) return;
    
    int ch = getch();
    switch (ch) {
        case 'q': case 'Q': 
            game->game_over = 1; 
            break;
        case 'p': case 'P':
            game->paused = !game->paused;
            break;
        case KEY_UP:    
            snake_set_direction(game->snake, DIR_UP); 
            break;
        case KEY_DOWN:  
            snake_set_direction(game->snake, DIR_DOWN); 
            break;
        case KEY_LEFT:  
            snake_set_direction(game->snake, DIR_LEFT); 
            break;
        case KEY_RIGHT: 
            snake_set_direction(game->snake, DIR_RIGHT); 
            break;
    }
}

void game_update(GameState* game) {
    if (!game || game->paused || game->game_over) return;
    
    // Обновление времени игры
    double current_time = get_current_time_seconds();
    if (game->last_update == 0) {
        game->last_update = current_time;
    }
    game->game_time += current_time - game->last_update;
    game->last_update = current_time;
    
    // Движение змейки с учетом режимов столкновений
    if (snake_move(game->snake, game->game_width, game->game_height, 
                   game->config.settings.wall_collision, 
                   game->config.settings.body_collision)) {
        
        // Проверка столкновения с яблоками
        for (int i = 0; i < game->apple_count; i++) {
            Position head = snake_get_head_position(game->snake);
            if ((head.x == game->apples[i].x || head.x == game->apples[i].x + 1) && 
                head.y == game->apples[i].y) {
                game->score += 10;
                
                // Рост змейки
                for (int g = 0; g < game->config.settings.growth_per_apple; g++) {
                    snake_grow(game->snake);
                }
                
                // Удаление съеденного яблока
                for (int j = i; j < game->apple_count - 1; j++) {
                    game->apples[j] = game->apples[j + 1];
                }
                game->apple_count--;
                
                // Увеличение скорости
                if (game->snake->length % 5 == 0 && game->speed > 20000) {
                    game->speed -= game->config.settings.speed_increment;
                }
                break;
            }
        }
        
        // Генерация новых яблок при необходимости
        if (game->apple_count < game->config.settings.max_apples) {
            game_generate_apples(game);
        }
        
        game_update_snake_graphics(game);
    } else {
        // Столкновение привело к завершению игры
        game->game_over = 1;
    }
}

void game_update_grid(GameState* game) {
    if (!game || !game->game_grid) return;
    
    // Очистка сетки
    for (int y = 0; y < game->game_height; y++) {
        for (int x = 0; x < game->game_width; x++) {
            game->game_grid[y][x] = (CellBuffer){0, 0};
        }
    }
    
    // Заполнение сетки данными змейки
    for (int i = 0; i < game->snake->length; i++) {
        int idx = (game->snake->tail + i) % game->snake->capacity;
        SnakeSegment* seg = &game->snake->segments[idx];
        int x = seg->pos.x, y = seg->pos.y;
        
        if (x < 0 || x >= game->game_width || y < 0 || y >= game->game_height) continue;
        
        // Логика определения направлений (сохранена из оригинала)
        if (idx != game->snake->tail) {
            int prev = (idx + game->snake->capacity - 1) % game->snake->capacity;
            SnakeSegment* prev_seg = &game->snake->segments[prev];
            int dx = seg->pos.x - prev_seg->pos.x;
            int dy = seg->pos.y - prev_seg->pos.y;
            
            if (dx == 1) game->game_grid[y][x].directions |= 0x4;
            else if (dx == -1) game->game_grid[y][x].directions |= 0x8;
            else if (dy == 1) game->game_grid[y][x].directions |= 0x1;
            else if (dy == -1) game->game_grid[y][x].directions |= 0x2;
        }
        
        game->game_grid[y][x].color_pair = seg->color_pair;
        
        if (idx == game->snake->head) continue;
        
        int next = (idx + 1) % game->snake->capacity;
        SnakeSegment* next_seg = &game->snake->segments[next];
        int dx = next_seg->pos.x - seg->pos.x;
        int dy = next_seg->pos.y - seg->pos.y;
        
        if (dx == 1) game->game_grid[y][x].directions |= 0x8;
        else if (dx == -1) game->game_grid[y][x].directions |= 0x4;
        else if (dy == 1) game->game_grid[y][x].directions |= 0x2;
        else if (dy == -1) game->game_grid[y][x].directions |= 0x1;
    }
}

// ОБНОВЛЕННАЯ ФУНКЦИЯ: используем свойство змейки вместо свойства игры
void game_update_snake_graphics(GameState* game) {
    if (!game || !game->snake || game->snake->length < 1) return;
    
    game_update_grid(game);
    
    // Обновление головы
    game->snake->segments[game->snake->head].symbol[0] = *SNAKE_HEAD_SYMBOLS[game->snake->direction];
    
    // ИСПРАВЛЕНИЕ: используем свойство змейки вместо настройки конфигурации
    if (game->snake->animate_colourful) {
        for (int i = 0; i < game->snake->length; i++) {
            int idx = (game->snake->tail + i) % game->snake->capacity;
            game->snake->segments[idx].color_pair = (i % 8) + 1;
        }
    } else if (game->snake->length > 1) {
        int prev = (game->snake->head - 1 + game->snake->capacity) % game->snake->capacity;
        game->snake->segments[game->snake->head].color_pair = 
            ((game->snake->segments[prev].color_pair + 6) % 8) + 1;
    }
}