#include "utils.h"

int min_int(int a, int b) { 
    return a < b ? a : b; 
}

int max_int(int a, int b) { 
    return a > b ? a : b; 
}

int clamp_int(int value, int min, int max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}