#include "render.h"
#include <wchar.h>

// Lookup-таблица для символов тела змейки (сохранена из оригинала)
const wchar_t BORDER_PIPES[16] = {
    L' ', L'║', L'║', L'║', L'═', L'╝', L'╗', L'╣',
    L'═', L'╚', L'╔', L'╠', L'═', L'╩', L'╦', L'╬'
};

// Таблица символов для рамки игрового поля
const wchar_t BORDER_SYMBOLS[] = L" ─│┌┐└┘";

void render_draw_borders(const GameState* game) {
    if (!game || !game->game_win) return;

    // Верхняя и нижняя границы
    for (int x = 1; x < game->game_width - 1; x++) {
        mvwaddwstr(game->game_win, 0, x, L"─");
        mvwaddwstr(game->game_win, game->game_height - 1, x, L"─");
    }

    // Боковые границы
    for (int y = 1; y < game->game_height - 1; y++) {
        mvwaddwstr(game->game_win, y, 0, L"│");
        mvwaddwstr(game->game_win, y, game->game_width - 1, L"│");
    }

    // Углы
    mvwaddwstr(game->game_win, 0, 0, L"┌");
    mvwaddwstr(game->game_win, 0, game->game_width - 1, L"┐");
    mvwaddwstr(game->game_win, game->game_height - 1, 0, L"└");
    mvwaddwstr(game->game_win, game->game_height - 1, game->game_width - 1, L"┘");
}

// В render_draw_info_panel() добавляем отображение режима игры:
void render_draw_info_panel(const GameState* game) {
    if (!game || !game->info_win || game->info_width == 0) return;

    wattron(game->info_win, COLOR_PAIR(9));
    
    // Очистка панели
    for (int y = 0; y < game->game_height; y++) {
        for (int x = 0; x < game->info_width; x++) {
            mvwaddch(game->info_win, y, x, ' ');
        }
    }

    // Боковая граница панели
    for (int y = 0; y < game->game_height; y++) {
        mvwaddwstr(game->info_win, y, 0, L"║");
    }

    // Текст информации
    mvwaddwstr(game->info_win, 0, 2, L"🐍 Змейка");
    
    // Режим игры
    const wchar_t* mode_name = config_get_mode_name(game->config.settings.game_mode);
    mvwaddwstr(game->info_win, 1, 2, L"Режим:");
    mvwaddwstr(game->info_win, 2, 2, mode_name);
    
    // Разделитель
    mvwaddwstr(game->info_win, 4, 2, L"──────────");
    
    // Статистика
    mvwprintw(game->info_win, 5, 2, "Очки: %d", game->score);
    mvwprintw(game->info_win, 6, 2, "Длина: %d", game->snake->length);
    mvwprintw(game->info_win, 7, 2, "Скорость: %d", 100 - (game->speed / 1000));
    
    // Время игры
    int minutes = (int)game->game_time / 60;
    int seconds = (int)game->game_time % 60;
    mvwprintw(game->info_win, 8, 2, "Время: %02d:%02d", minutes, seconds);
    
    // Разделитель
    mvwaddwstr(game->info_win, 10, 2, L"──────────");
    
    mvwprintw(game->info_win, 11, 2, "Управление:");
    mvwprintw(game->info_win, 12, 2, "←↑↓→ - движение");
    mvwprintw(game->info_win, 13, 2, "p - пауза");
    mvwprintw(game->info_win, 14, 2, "q - выход");
    
    mvwprintw(game->info_win, 16, 2, "Яблоки: 🍎");
    mvwprintw(game->info_win, 17, 2, "Змейка: ●");

    wattroff(game->info_win, COLOR_PAIR(9));
}

void render_draw_snake(const GameState* game) {
    if (!game || !game->game_win || !game->game_grid) return;

    // Отрисовка тела змейки по сетке
    for (int y = 0; y < game->game_height; y++) {
        for (int x = 0; x < game->game_width; x++) {
            if (game->game_grid[y][x].directions) {
                wchar_t symbol[2] = { BORDER_PIPES[game->game_grid[y][x].directions], 0 };
                wattron(game->game_win, COLOR_PAIR(game->game_grid[y][x].color_pair));
                mvwaddwstr(game->game_win, y, x, symbol);
                wattroff(game->game_win, COLOR_PAIR(game->game_grid[y][x].color_pair));
            }
        }
    }

    // Отрисовка головы
    if (game->snake->length > 0) {
        SnakeSegment* head = &game->snake->segments[game->snake->head];
        wattron(game->game_win, COLOR_PAIR(head->color_pair) | A_BOLD);
        mvwaddwstr(game->game_win, head->pos.y, head->pos.x, head->symbol);
        wattroff(game->game_win, COLOR_PAIR(head->color_pair) | A_BOLD);
    }
}

// ИСПРАВЛЕННАЯ ФУНКЦИЯ - отрисовываем все яблоки
void render_draw_apples(const GameState* game) {
    if (!game || !game->game_win) return;

    wattron(game->game_win, COLOR_PAIR(10) | A_BOLD);
    for (int i = 0; i < game->apple_count; i++) {
        mvwaddwstr(game->game_win, game->apples[i].y, game->apples[i].x, APPLE_SYMBOL);
    }
    wattroff(game->game_win, COLOR_PAIR(10) | A_BOLD);
}

void render_draw_all(const GameState* game) {
    if (!game) return;

    werase(game->game_win);
    if (game->info_win) {
        werase(game->info_win);
    }

    render_draw_borders(game);
    render_draw_info_panel(game);
    render_draw_snake(game);
    render_draw_apples(game); // Используем исправленную функцию

    // Используем настройки двойной буферизации из конфигурации
    if (game->config.settings.double_buffering) {
        wnoutrefresh(game->game_win);
        if (game->info_win) {
            wnoutrefresh(game->info_win);
        }
        doupdate();
    } else {
        wrefresh(game->game_win);
        if (game->info_win) {
            wrefresh(game->info_win);
        }
    }
}