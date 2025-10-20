#define _XOPEN_SOURCE 700
#include <locale.h>
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <wchar.h>
#include "game.h"
#include "render.h"
#include "config.h"

int main() {
    setlocale(LC_ALL, "");
    srand(time(NULL));

    // Инициализация ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(0);

    if (!has_colors()) {
        endwin();
        printf("Терминал не поддерживает цвета!\n");
        return 1;
    }

    // Создание состояния игры
    GameState* game = game_create();
    if (!game) {
        endwin();
        printf("Не удалось создать состояние игры!\n");
        return 1;
    }

    // Инициализация размеров, цветов и сетки
    game_init_sizes(game);
    game_init_colors();
    game_init_grid(game);

    // Создание окон
    game->game_win = newwin(game->game_height, game->game_width, 0, 0);
    if (game->info_width > 0) {
        game->info_win = newwin(game->game_height, game->info_width, 0, game->game_width);
    } else {
        game->info_win = NULL;
    }

    // ОБНОВЛЕНИЕ: передаем настройку анимации при создании змейки
    game->snake = snake_create(game->game_width / 2, game->game_height / 2, 
                               game->config.settings.animate_snake);
    if (!game->snake) {
        game_destroy(game);
        endwin();
        printf("Не удалось создать змейку!\n");
        return 1;
    }

    // Генерация яблок
    game_generate_apples(game);

    // Основной игровой цикл
    while (!game->game_over) {
        render_draw_all(game);
        game_handle_input(game);
        game_update(game);
        usleep(game->speed);
    }

    // Сохранение рекорда если он достаточно высокий
    if (game->score > 0) {
        HighScore new_score = {
            .score = game->score,
            .snake_length = game->snake->length,
            .game_time = game->game_time,
            .timestamp = time(NULL)
        };
        // Используем wcscpy для широких строк
        wcscpy(new_score.player_name, L"Игрок"); // В будущем можно запросить имя
        
        config_add_highscore(&game->config, &new_score);
        config_save(&game->config, "settings.cfg");
    }

    // Завершение
    game_destroy(game);
    endwin();

    printf("Игра окончена! Ваш счёт: %d\n", game->score);

    return 0;
}