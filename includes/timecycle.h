#ifndef TIMECYCLE_H
#define TIMECYCLE_H

// including header
#include "raylib.h"
#include <time.h>
#include <stdlib.h>

#define FOG_CLOUDS_COUNT    6
#define FOG_BULLES_PER_CLOUD 60
#define MAX_SMOKE_PARTICLES 200
#define MAX_RAIN_DROPS      350

typedef struct s_time {
    time_t	nonformated_time;
    struct tm	*elapsed_second;
    char	h[3];
    char	min[3];
    char	sec[3];
    int		secondes;
    int		minutes;
    int		hours;
    float	time;
} t_time;

typedef struct s_sky {
    float value;
} t_sky;

typedef struct s_sun {
    float radius;
    Vector2 center;
    float angle;
} t_sun;
 
typedef struct s_bulle {
	Vector2 offset;
	float   size;
	float   alpha;
} t_bulle;

typedef struct s_cloud {
	Vector2  pos;
	float    speed_x;
	float    speed_y;
	t_bulle  bulles[FOG_BULLES_PER_CLOUD];
} t_cloud;

typedef struct s_smoke_particle {
	Vector2 position;
	Vector2 velocity;
	float   size;
	float   alpha;
	float   wobble;
	bool    active;
} t_smoke_particle;

typedef struct s_rain_drop {
	Vector2 pos;
	float   speed;
	float   length;
} t_rain_drop;

typedef struct s_weather {
	bool             fog_active;
	t_cloud          fog_near[FOG_CLOUDS_COUNT];
	t_cloud          fog_far[FOG_CLOUDS_COUNT];

	bool             smoke_active;
	t_smoke_particle smoke[MAX_SMOKE_PARTICLES];
	Vector2          smoke_origin;
	bool             rain_active;
	t_rain_drop      rain[MAX_RAIN_DROPS];
	bool             thunder_active;
	float            thunder_timer;
	bool             lightning_flash;
	bool             lightning_draw;
	Sound            thunder_sound;
	bool             thunder_sound_loaded;
} t_weather;


void    sleep_sec(double sec);
void	InitTimeCycle(t_time *times, t_sky *sky, t_sun *sun, int screen_width, int screen_height);
void	UpdateTime(t_time *time, float dt);
void    UpdateSky(t_time *time, t_sky *sky);
void	UpdateSun(t_sun *sun, t_time time, int screen_width, int screen_height);
void    DrawTime(t_time time);
void    DrawSky(t_sky sky);
void	DrawSun(t_sun sun);

#endif
