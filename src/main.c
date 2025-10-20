#define _XOPEN_SOURCE 700
#include <locale.h>
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "game.h"
#include "render.h"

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

    // Инициализация змейки и яблока
    game->snake = snake_create(game->game_width / 2, game->game_height / 2);
    if (!game->snake) {
        game_destroy(game);
        endwin();
        printf("Не удалось создать змейку!\n");
        return 1;
    }

    game_generate_apple(game);

    // Основной игровой цикл
    while (!game->game_over) {
        render_draw_all(game);
        game_handle_input(game);
        game_update(game);
        usleep(game->speed);
    }

    // Завершение
    game_destroy(game);
    endwin();

    printf("Игра окончена! Ваш счёт: %d\n", game->score);

    return 0;
}