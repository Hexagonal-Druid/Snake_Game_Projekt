#ifndef RENDER_H
#define RENDER_H

#include "game.h"

// Константы для отрисовки
extern const wchar_t BORDER_PIPES[];
extern const wchar_t BORDER_SYMBOLS[];

// Функции отрисовки
void render_draw_borders(const GameState* game);
void render_draw_info_panel(const GameState* game);
void render_draw_snake(const GameState* game);
void render_draw_apple(const GameState* game);
void render_draw_all(const GameState* game);

#endif