#ifndef UTILS_H
#define UTILS_H

#include <wchar.h>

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

// Вспомогательные функции
int min_int(int a, int b);
int max_int(int a, int b);
int clamp_int(int value, int min, int max);

#endif