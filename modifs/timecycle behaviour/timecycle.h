#ifndef TEST_UTILS_H
#define TEST_UTILS_H

// including header
#include "raylib.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

typedef struct s_time {
    time_t		nonformated_time;
	struct tm	*elapsed_second;
    char    h[3];
	char	min[3];
	char	sec[3];
    int secondes;
    int minutes;
    int hours;
    float time;
} t_time;

typedef struct s_sky {
    float value;
} t_sky;

typedef struct s_sun {
    float radius;
    Vector2 center;
    float angle;
    float speed;
} t_sun;

// prototypes
void    sleep_sec(double sec);
void	InitTimeCycle(t_time *times, t_sky *sky, t_sun *sun);
void	UpdateTime(t_time *time, float dt);
void    UpdateSky(t_time *time, t_sky *sky);
void    DrawTime(t_time time);
void    DrawSky(t_sky sky);
void	DrawSun(t_sun *sun);

#endif
