#include "ui.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

void ui_draw_centered_text(WINDOW* win, int y, const wchar_t* text) {
    int width = getmaxx(win);
    int text_len = wcslen(text);
    int x = (width - text_len) / 2;
    mvwaddwstr(win, y, x, text);
}

int ui_get_menu_selection(WINDOW* win, const wchar_t** options, int option_count, int start_y) {
    int selected = 0;
    int ch;
    
    keypad(win, TRUE);
    nodelay(win, FALSE);
    
    while (1) {
        // Отрисовываем все опции
        for (int i = 0; i < option_count; i++) {
            int y = start_y + i * 2;
            if (i == selected) {
                wattron(win, A_REVERSE);
            }
            ui_draw_centered_text(win, y, options[i]);
            if (i == selected) {
                wattroff(win, A_REVERSE);
            }
        }
        wrefresh(win);
        
        ch = wgetch(win);
        switch (ch) {
            case KEY_UP:
                selected--;
                if (selected < 0) selected = option_count - 1;
                break;
            case KEY_DOWN:
                selected++;
                if (selected >= option_count) selected = 0;
                break;
            case 10: // Enter
                return selected;
            case 'q':
                return -1;
        }
    }
}

void ui_show_main_menu(GameState* game) {
    WINDOW* menu_win = newwin(game->game_height, game->game_width, 0, 0);
    keypad(menu_win, TRUE);
    
    const wchar_t* title = L"🐍 ЗМЕЙКА 🐍";
    const wchar_t* options[] = {
        L"🎮 Начать игру",
        L"⚙️  Настройки",
        L"🏆 Рекорды", 
        L"🚪 Выход"
    };
    int option_count = 4;
    
    while (1) {
        werase(menu_win);
        
        // Рамка
        box(menu_win, 0, 0);
        
        // Заголовок
        wattron(menu_win, A_BOLD | COLOR_PAIR(3));
        ui_draw_centered_text(menu_win, 2, title);
        wattroff(menu_win, A_BOLD | COLOR_PAIR(3));
        
        // Версия
        wattron(menu_win, COLOR_PAIR(8));
        ui_draw_centered_text(menu_win, 4, L"Версия 2.0");
        wattroff(menu_win, COLOR_PAIR(8));
        
        // Опции меню
        int selection = ui_get_menu_selection(menu_win, options, option_count, 8);
        
        switch (selection) {
            case 0: // Начать игру
                delwin(menu_win);
                return; // Возвращаемся в игру
            case 1: // Настройки
                ui_show_settings(game);
                break;
            case 2: // Рекорды
                ui_show_highscores(game);
                break;
            case 3: // Выход
                game->game_over = 1; // Устанавливаем флаг выхода из программы
                delwin(menu_win);
                return;
            case -1: // Выход по 'q'
                game->game_over = 1;
                delwin(menu_win);
                return;
        }
    }
}

void ui_show_pause_menu(GameState* game) {
    WINDOW* pause_win = newwin(15, 40, 
                              (game->game_height - 15) / 2, 
                              (game->game_width - 40) / 2);
    keypad(pause_win, TRUE);
    
    const wchar_t* title = L"⏸️  ПАУЗА";
    const wchar_t* options[] = {
        L"▶️  Продолжить",
        L"🔁 Начать заново",
        L"🏠 В главное меню"
    };
    int option_count = 3;
    
    box(pause_win, 0, 0);
    wattron(pause_win, A_BOLD | COLOR_PAIR(4));
    ui_draw_centered_text(pause_win, 2, title);
    wattroff(pause_win, A_BOLD | COLOR_PAIR(4));
    
    int selection = ui_get_menu_selection(pause_win, options, option_count, 6);
    
    switch (selection) {
        case 0: // Продолжить
            // Ничего не делаем, просто продолжаем игру
            break;
        case 1: // Начать заново
            // Устанавливаем флаг для перезапуска игры
            game->game_over = 1;
            break;
        case 2: // В главное меню
            // Устанавливаем флаг для выхода в главное меню
            game->game_over = 1;
            break;
        case -1: // Выход по 'q' - продолжаем игру
            break;
    }
    
    delwin(pause_win);
}

void ui_show_game_over(GameState* game) {
    WINDOW* game_over_win = newwin(15, 50, 
                                  (game->game_height - 15) / 2, 
                                  (game->game_width - 50) / 2);
    keypad(game_over_win, TRUE);
    
    const wchar_t* title = L"💀 ИГРА ОКОНЧЕНА";
    wchar_t score_text[64];
    swprintf(score_text, 64, L"🏆 Ваш счёт: %d", game->score);
    
    const wchar_t* options[] = {
        L"🔁 Играть снова",
        L"🏠 В главное меню"
    };
    int option_count = 2;
    
    box(game_over_win, 0, 0);
    
    // Заголовок
    wattron(game_over_win, A_BOLD | COLOR_PAIR(1));
    ui_draw_centered_text(game_over_win, 2, title);
    wattroff(game_over_win, A_BOLD | COLOR_PAIR(1));
    
    // Счёт
    wattron(game_over_win, COLOR_PAIR(3));
    ui_draw_centered_text(game_over_win, 4, score_text);
    wattroff(game_over_win, COLOR_PAIR(3));
    
    // Длина змейки
    wchar_t length_text[64];
    swprintf(length_text, 64, L"📏 Длина змейки: %d", game->snake->length);
    ui_draw_centered_text(game_over_win, 5, length_text);
    
    // Время игры
    int minutes = (int)game->game_time / 60;
    int seconds = (int)game->game_time % 60;
    wchar_t time_text[64];
    swprintf(time_text, 64, L"⏱️  Время: %02d:%02d", minutes, seconds);
    ui_draw_centered_text(game_over_win, 6, time_text);
    
    int selection = ui_get_menu_selection(game_over_win, options, option_count, 8);
    
    if (selection == 1) { // В главное меню
        game->game_over = 1;
    }
    // Если selection == 0 (Играть снова), ничего не делаем - игра перезапустится
    
    delwin(game_over_win);
}

void ui_show_highscores(GameState* game) {
    WINDOW* hs_win = newwin(game->game_height, game->game_width, 0, 0);
    keypad(hs_win, TRUE);
    
    const wchar_t* title = L"🏆 ТАБЛИЦА РЕКОРДОВ";
    
    box(hs_win, 0, 0);
    wattron(hs_win, A_BOLD | COLOR_PAIR(3));
    ui_draw_centered_text(hs_win, 1, title);
    wattroff(hs_win, A_BOLD | COLOR_PAIR(3));
    
    // Заголовки колонок
    wattron(hs_win, A_BOLD);
    mvwaddwstr(hs_win, 3, 2, L"№");
    mvwaddwstr(hs_win, 3, 6, L"Имя");
    mvwaddwstr(hs_win, 3, 20, L"Счёт");
    mvwaddwstr(hs_win, 3, 28, L"Длина");
    mvwaddwstr(hs_win, 3, 36, L"Режим");
    wattroff(hs_win, A_BOLD);
    
    // Данные рекордов
    for (int i = 0; i < game->config.highscore_count; i++) {
        HighScore* hs = &game->config.highscores[i];
        
        // Номер
        mvwprintw(hs_win, 5 + i, 2, "%d.", i + 1);
        
        // Имя
        mvwaddwstr(hs_win, 5 + i, 6, hs->player_name);
        
        // Счёт
        mvwprintw(hs_win, 5 + i, 20, "%d", hs->score);
        
        // Длина
        mvwprintw(hs_win, 5 + i, 28, "%d", hs->snake_length);
        
        // Режим
        const wchar_t* mode_name = config_get_mode_name(hs->game_mode);
        mvwaddwstr(hs_win, 5 + i, 36, mode_name);
    }
    
    // Если нет рекордов
    if (game->config.highscore_count == 0) {
        ui_draw_centered_text(hs_win, 5, L"Пока нет рекордов!");
    }
    
    ui_draw_centered_text(hs_win, game->game_height - 2, L"Нажмите любую клавишу для возврата");
    wgetch(hs_win);
    
    delwin(hs_win);
}

void ui_show_settings(GameState* game) {
    // В этой версии просто показываем сообщение
    WINDOW* settings_win = newwin(10, 40, 
                                 (game->game_height - 10) / 2, 
                                 (game->game_width - 40) / 2);
    keypad(settings_win, TRUE);
    
    box(settings_win, 0, 0);
    wattron(settings_win, A_BOLD);
    ui_draw_centered_text(settings_win, 2, L"⚙️  НАСТРОЙКИ");
    wattroff(settings_win, A_BOLD);
    
    ui_draw_centered_text(settings_win, 4, L"Настройки изменяются в файле");
    ui_draw_centered_text(settings_win, 5, L"settings.cfg");
    
    ui_draw_centered_text(settings_win, 7, L"Нажмите любую клавишу");
    wgetch(settings_win);
    
    delwin(settings_win);
}

void ui_show_loading_screen(void) {
    WINDOW* load_win = newwin(LINES, COLS, 0, 0);
    
    const wchar_t* title = L"🐍 ЗМЕЙКА 🐍";
    const wchar_t* loading = L"Загрузка...";
    
    wattron(load_win, A_BOLD | COLOR_PAIR(2));
    ui_draw_centered_text(load_win, LINES / 2 - 1, title);
    wattroff(load_win, A_BOLD | COLOR_PAIR(2));
    
    wattron(load_win, COLOR_PAIR(8));
    ui_draw_centered_text(load_win, LINES / 2 + 1, loading);
    wattroff(load_win, COLOR_PAIR(8));
    
    wrefresh(load_win);
    delwin(load_win);
}