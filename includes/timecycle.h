#ifndef TIMECYCLE_H
#define TIMECYCLE_H

// including header
#include "raylib.h"
#include <time.h>
#include <stdlib.h>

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
} t_sun;

// prototypes
void    sleep_sec(double sec);
void	InitTimeCycle(t_time *times, t_sky *sky, t_sun *sun, int screen_width, int screen_height);
void	UpdateTime(t_time *time, float dt);
void    UpdateSky(t_time *time, t_sky *sky);
void	UpdateSun(t_sun *sun, t_time time, int screen_width, int screen_height);
void    DrawTime(t_time time);
void    DrawSky(t_sky sky);
void	DrawSun(t_sun sun);

#endif
