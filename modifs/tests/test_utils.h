#ifndef TEST_UTILS_H
#define TEST_UTILS_H

// including header
#include "raylib.h"
#include <stdio.h>
#include <time.h>

typedef struct s_time {
    int secondes;
    int minutes;
    int heures;
} t_time;

// prototypes
void sleep_sec(double sec);
void	InitTime(t_time *time);
void	UpdateTime(t_time *time);

#endif
