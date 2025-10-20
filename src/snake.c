#include "snake.h"
#include <stdlib.h>
#include <wchar.h>

// Глобальные константы для головы змейки
const wchar_t* SNAKE_HEAD_SYMBOLS[] = {L"▶", L"▼", L"◀", L"▲"};

// ОБНОВЛЕННАЯ ФУНКЦИЯ: добавляем параметр animate_colourful
Snake* snake_create(int start_x, int start_y, int animate_colourful) {
    Snake* snake = malloc(sizeof(Snake));
    if (!snake) return NULL;
    
    snake->capacity = 16;
    snake->segments = malloc(sizeof(SnakeSegment) * snake->capacity);
    if (!snake->segments) {
        free(snake);
        return NULL;
    }
    
    // Инициализация начальных сегментов
    for (int i = 0; i < 3; i++) {
        snake->segments[i].pos = (Position){start_x - 2 + i, start_y};
        snake->segments[i].symbol[0] = L'●';
        snake->segments[i].symbol[1] = L'\0';
        snake->segments[i].color_pair = (i % 8) + 1;
    }
    
    snake->head = 2;
    snake->tail = 0;
    snake->length = 3;
    snake->growth = 0;
    snake->direction = DIR_RIGHT;
    snake->animate_colourful = animate_colourful;  // Устанавливаем свойство анимации
    
    return snake;
}

void snake_destroy(Snake* snake) {
    if (snake) {
        if (snake->segments) {
            free(snake->segments);
        }
        free(snake);
    }
}

void snake_set_direction(Snake* snake, Direction new_direction) {
    // Запрет разворота на 180 градусов
    if ((snake->direction == DIR_RIGHT && new_direction == DIR_LEFT) ||
        (snake->direction == DIR_LEFT && new_direction == DIR_RIGHT) ||
        (snake->direction == DIR_UP && new_direction == DIR_DOWN) ||
        (snake->direction == DIR_DOWN && new_direction == DIR_UP)) {
        return;
    }
    snake->direction = new_direction;
}

// УЛУЧШЕННАЯ ФУНКЦИЯ: более надежная обработка столкновений
int snake_move(Snake* snake, int game_width, int game_height,
               CollisionBehavior wall_behavior, CollisionBehavior body_behavior) {
    if (!snake || snake->length == 0) return 0;
    
    Position new_head = snake_get_head_position(snake);
    
    // Вычисление новой позиции головы
    switch (snake->direction) {
        case DIR_RIGHT: new_head.x++; break;
        case DIR_LEFT:  new_head.x--; break;
        case DIR_UP:    new_head.y--; break;
        case DIR_DOWN:  new_head.y++; break;
    }
    
    // Обработка столкновения со стенами
    int wall_collision = 0;
    if (new_head.x < 0 || new_head.x >= game_width || 
        new_head.y < 0 || new_head.y >= game_height) {
        
        wall_collision = 1;
        
        switch (wall_behavior) {
            case COLLISION_STOP:
                return 0; // Движение невозможно
                
            case COLLISION_TELEPORT:
                // Телепортация через границы
                if (new_head.x < 0) new_head.x = game_width - 1;
                else if (new_head.x >= game_width) new_head.x = 0;
                if (new_head.y < 0) new_head.y = game_height - 1;
                else if (new_head.y >= game_height) new_head.y = 0;
                break;
                
            case COLLISION_CUT:
                // Обрезка хвоста при выходе за границы
                // В этой простой реализации просто телепортируем
                if (new_head.x < 0) new_head.x = game_width - 1;
                else if (new_head.x >= game_width) new_head.x = 0;
                if (new_head.y < 0) new_head.y = game_height - 1;
                else if (new_head.y >= game_height) new_head.y = 0;
                break;
                
            case COLLISION_PASS:
                // Прохождение сквозь стены - ничего не делаем
                // Голова может выйти за границы, это нормально
                break;
                
            default:
                // По умолчанию - телепортация
                if (new_head.x < 0) new_head.x = game_width - 1;
                else if (new_head.x >= game_width) new_head.x = 0;
                if (new_head.y < 0) new_head.y = game_height - 1;
                else if (new_head.y >= game_height) new_head.y = 0;
                break;
        }
    }
    
    // Обработка столкновения с телом
    int body_collision = snake_check_collision(snake, new_head.x, new_head.y);
    if (body_collision) {
        switch (body_behavior) {
            case COLLISION_STOP:
                return 0; // Столкновение с телом - конец игры
                
            case COLLISION_TELEPORT:
                // Для тела телепортация не имеет смысла, поэтому стоп
                return 0;
                
            case COLLISION_CUT:
                // Обрезка тела - находим точку столкновения и обрезаем
                for (int i = 0; i < snake->length; i++) {
                    int idx = (snake->tail + i) % snake->capacity;
                    Position pos = snake->segments[idx].pos;
                    if (pos.x == new_head.x && pos.y == new_head.y) {
                        // Обрезаем до этой точки
                        snake->tail = (idx + 1) % snake->capacity;
                        snake->length = snake->length - i - 1;
                        if (snake->length < 1) return 0; // Вся змейка срезана
                        break;
                    }
                }
                break;
                
            case COLLISION_PASS:
                // Прохождение сквозь тело - ничего не делаем
                // Позволяем змейке проходить сквозь себя
                break;
                
            default:
                // По умолчанию - остановка
                return 0;
        }
    }
    
    // Расширение массива при необходимости
    if (snake->length >= snake->capacity) {
        int new_capacity = snake->capacity * 2;
        SnakeSegment* new_segments = malloc(sizeof(SnakeSegment) * new_capacity);
        if (!new_segments) return 0;
        
        // Копирование сегментов в новый массив
        for (int i = 0; i < snake->length; i++) {
            int old_idx = (snake->tail + i) % snake->capacity;
            new_segments[i] = snake->segments[old_idx];
        }
        
        free(snake->segments);
        snake->segments = new_segments;
        snake->capacity = new_capacity;
        snake->tail = 0;
        snake->head = snake->length - 1;
    }
    
    // Добавление новой головы
    int new_head_idx = (snake->head + 1) % snake->capacity;
    snake->segments[new_head_idx].pos = new_head;
    snake->segments[new_head_idx].symbol[0] = *SNAKE_HEAD_SYMBOLS[snake->direction];
    snake->segments[new_head_idx].symbol[1] = L'\0';
    snake->segments[new_head_idx].color_pair = ((snake->segments[snake->head].color_pair + 6) % 8) + 1;
    
    snake->head = new_head_idx;
    
    // Удаление хвоста (если не растём)
    if (snake->growth) {
        snake->length++;
        snake->growth--;
    } else {
        snake->tail = (snake->tail + 1) % snake->capacity;
    }
    
    return 1;
}

void snake_grow(Snake* snake) {
    if (snake) {
        snake->growth++;
        // Хвост не удаляется в следующем движении
    }
}

int snake_check_collision(const Snake* snake, int x, int y) {
    if (!snake) return 0;
    
    for (int i = 0; i < snake->length; i++) {
        int idx = (snake->tail + i) % snake->capacity;
        Position pos = snake->segments[idx].pos;
        if (pos.x == x && pos.y == y) {
            return 1;
        }
    }
    return 0;
}

Position snake_get_head_position(const Snake* snake) {
    Position pos = {0, 0};
    if (snake && snake->length > 0) {
        pos = snake->segments[snake->head].pos;
    }
    return pos;
}