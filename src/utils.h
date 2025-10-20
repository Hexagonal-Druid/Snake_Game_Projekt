#ifndef UTILS_H
#define UTILS_H

#include <wchar.h>
#include <time.h>

// Базовые типы данных
typedef struct { 
    int x, y; 
} Position;

typedef enum { 
    DIR_RIGHT, 
    DIR_DOWN, 
    DIR_LEFT, 
    DIR_UP 
} Direction;

// Режимы столкновений
typedef enum {
    COLLISION_STOP,      // Остановка при столкновении
    COLLISION_TELEPORT,  // Телепортация через границы
    COLLISION_CUT,       // Обрезка хвоста
    COLLISION_PASS       // Прохождение сквозь
} CollisionBehavior;

// Вспомогательные функции
int min_int(int a, int b);
int max_int(int a, int b);
int clamp_int(int value, int min, int max);
double get_current_time_seconds(void);

#endif