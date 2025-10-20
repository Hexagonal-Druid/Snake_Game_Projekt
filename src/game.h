#ifndef GAME_H
#define GAME_H

#include <ncursesw/curses.h>
#include "snake.h"
#include "utils.h"

// Структура для игровой сетки
typedef struct { 
    unsigned char directions; 
    int color_pair; 
} CellBuffer;

// Основное состояние игры
typedef struct {
    Snake* snake;
    Position apple;
    int score;
    int game_over;
    int paused;
    int speed;
    
    // Окна ncurses
    WINDOW* game_win;
    WINDOW* info_win;
    
    // Размеры
    int game_width;
    int game_height;
    int info_width;
    int total_width;
    
    // Настройки
    int animate_colourful_snake;
    int use_double_buffering;
    
    // Игровая сетка
    CellBuffer** game_grid;
} GameState;

// Объявления констант (extern)
extern const wchar_t* APPLE_SYMBOL;

// Функции управления игрой
GameState* game_create(void);
void game_destroy(GameState* game);
void game_init_sizes(GameState* game);
void game_init_colors(void);
void game_init_grid(GameState* game);
void game_free_grid(GameState* game);
void game_generate_apple(GameState* game);
void game_handle_input(GameState* game);
void game_update(GameState* game);
void game_update_grid(GameState* game);
void game_update_snake_graphics(GameState* game);

#endif