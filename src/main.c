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
#include "ui.h"

// НОВАЯ ФУНКЦИЯ: Обработка сохранения рекорда
void handle_highscore_saving(GameState* game) {
    if (!game || !game->save_highscore || game->score <= 0) {
        return;
    }
    
    // Проверяем, является ли результат рекордом
    int is_highscore = config_is_highscore(&game->config, game->score);
    
    if (is_highscore) {
        HighScore new_score = {
            .score = game->score,
            .snake_length = game->snake->length,
            .game_time = game->game_time,
            .timestamp = time(NULL),
            .game_mode = game->config.settings.game_mode
        };
        wcscpy(new_score.player_name, L"Игрок"); // Значение по умолчанию
        
        // Запрашиваем имя игрока
        if (ui_enter_player_name(game, &new_score)) {
            // Добавляем рекорд в таблицу
            if (config_add_highscore(&game->config, &new_score)) {
                // Сохраняем таблицу рекордов
                config_save_highscores(&game->config, "highscores.cfg");
            }
        }
    }
    
    // Сбрасываем флаг после обработки
    game->save_highscore = 0;
}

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

    // Инициализация цветов
    game_init_colors();

    // Показываем экран загрузки
    ui_show_loading_screen();
    usleep(800000); // Задержка для отображения экрана загрузки

    int program_running = 1;
    
    while (program_running) {
        // Создание состояния игры
        GameState* game = game_create();
        if (!game) {
            endwin();
            printf("Не удалось создать состояние игры!\n");
            return 1;
        }

        // Загружаем таблицу рекордов
        config_load_highscores(&game->config, "highscores.cfg");

        // Инициализация размеров и сетки
        game_init_sizes(game);
        game_init_grid(game);

        // Создание окон
        game->game_win = newwin(game->game_height, game->game_width, 0, 0);
        if (game->info_width > 0) {
            game->info_win = newwin(game->game_height, game->info_width, 0, game->game_width);
        } else {
            game->info_win = NULL;
        }

        // Показываем главное меню
        ui_show_main_menu(game);

        // Если пользователь выбрал "Выход" в главном меню, завершаем программу
        if (game->game_over) {
            // Сохраняем настройки перед выходом
            config_save(&game->config, "settings.cfg");
            config_save_highscores(&game->config, "highscores.cfg");
            game_destroy(game);
            break;
        }

        // Инициализация змейки
        game->snake = snake_create(game->game_width / 2, game->game_height / 2, 
                                   game->config.settings.animate_snake);
        if (!game->snake) {
            game_destroy(game);
            endwin();
            printf("Не удалось создать змейку!\n");
            return 1;
        }

        // Сброс состояния игры
        if (game->apples) {
            free(game->apples);
            game->apples = NULL;
        }
        game->apple_count = 0;
        game->score = 0;
        game->game_over = 0;
        game->paused = 0;
        game->speed = game->config.settings.initial_speed;
        game->game_time = 0;
        game->last_update = 0;
        game->save_highscore = 0; // Сбрасываем флаг сохранения

        // Генерация яблок
        game_generate_apples(game);

        int game_session_active = 1;
        
        // Основной игровой цикл
        while (game_session_active && !game->game_over) {
            render_draw_all(game);
            game_handle_input(game);
            
            // Обработка паузы
            if (game->paused) {
                ui_show_pause_menu(game);
                
                // Проверяем, не нужно ли выйти из игровой сессии
                if (game->game_over) {
                    // Если game_over установлен в паузе, значит пользователь выбрал выход
                    game_session_active = 0;
                } else {
                    game->paused = 0;
                }
                continue;
            }
            
            game_update(game);
            usleep(game->speed);
        }

        // ОБРАБОТКА СОХРАНЕНИЯ РЕКОРДА ПЕРЕД ЛЮБЫМ ВЫХОДОМ ИЗ ИГРЫ
        handle_highscore_saving(game);

        // Если игра завершилась (не по паузе и не по выходу), показываем экран завершения
        if (!game->game_over && game_session_active) {
            // Показываем экран завершения игры
            ui_show_game_over(game);
            
            // Если пользователь выбрал "В главное меню" в game_over, устанавливаем флаг
            if (game->game_over) {
                game_session_active = 0;
            } else {
                // Пользователь выбрал "Играть снова" - перезапускаем игру в этой же сессии
                continue;
            }
        }

        // Сохраняем настройки и таблицу рекордов перед выходом из игровой сессии
        config_save(&game->config, "settings.cfg");
        config_save_highscores(&game->config, "highscores.cfg");

        // Очищаем ресурсы игры перед следующим циклом
        game_destroy(game);
    }

    // Завершение программы
    endwin();
    return 0;
}