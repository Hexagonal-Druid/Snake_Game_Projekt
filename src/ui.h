#ifndef UI_H
#define UI_H

#include "game.h"

// Состояния игры
typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER,
    STATE_HIGHSCORES,
    STATE_SETTINGS
} GameStateType;

// Функции пользовательского интерфейса
void ui_show_main_menu(GameState* game);
void ui_show_pause_menu(GameState* game);
void ui_show_game_over(GameState* game);
void ui_show_highscores(GameState* game);
void ui_show_settings(GameState* game);
void ui_show_loading_screen(void);

// Вспомогательные функции
void ui_draw_centered_text(WINDOW* win, int y, const wchar_t* text);
int ui_get_menu_selection(WINDOW* win, const wchar_t** options, int option_count, int start_y);

// НОВАЯ ФУНКЦИЯ: Ввод имени игрока
int ui_enter_player_name(GameState* game, HighScore* highscore);

#endif