#ifndef TIMECYCLE_H
#define TIMECYCLE_H

// including header
#include <time.h>
#include <stdlib.h>

#define CLOUDS_COUNT 6
#define BULLES_PER_CLOUDS 60

typedef struct s_bulle {
	Vector2 offset;
	float size;
	float alpha;
} t_bulle;

typedef struct s_cloud {
	Vector2 pos;
	float speedX;
	float speedY;
	t_bulle bulles[BULLES_PER_CLOUDS];
} t_cloud;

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
void	InitTimeCycle(t_time *times, t_sky *sky, t_sun *sun, int screen_width, int screen_height);
void	InitClouds(t_cloud *cloud, int nb, float min_speed, float max_speed, int  screen_width, int screen_height);
void	UpdateClouds(t_cloud *cloud, int nb, int  screen_width, int screen_height);
void	DrawClouds(t_cloud *cloud, int nb);
void	UpdateTime(t_time *time, float dt);
void    UpdateSky(t_time *time, t_sky *sky);
void    DrawTime(t_time time);
void    DrawSky(t_sky sky);
void	DrawSun(t_sun *sun);

#endif
