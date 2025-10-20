#ifndef SNAKE_H
#define SNAKE_H

#include "utils.h"

// Сегмент змейки
typedef struct { 
    Position pos;
    wchar_t symbol[3];  // Для широких символов
    int color_pair;
} SnakeSegment;

// Основная структура змейки
typedef struct {
    SnakeSegment* segments;
    int capacity;
    int head;
    int tail;  
    int length;
    int growth;
    Direction direction;
    int animate_colourful;  // ПЕРЕНЕСЕНО: индивидуальное свойство змейки
} Snake;

// Функции управления змейкой
Snake* snake_create(int start_x, int start_y, int animate_colourful);
void snake_destroy(Snake* snake);
void snake_set_direction(Snake* snake, Direction new_direction);
int snake_move(Snake* snake, int game_width, int game_height, 
               CollisionBehavior wall_behavior, CollisionBehavior body_behavior);
void snake_grow(Snake* snake);
int snake_check_collision(const Snake* snake, int x, int y);
Position snake_get_head_position(const Snake* snake);

// Константы для отрисовки
extern const wchar_t* SNAKE_HEAD_SYMBOLS[];

#endif