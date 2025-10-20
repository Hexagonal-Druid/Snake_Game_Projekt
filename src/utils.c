#include "utils.h"
#include <sys/time.h>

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

double get_current_time_seconds(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}