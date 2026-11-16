#ifndef TIMECYCLE_H
#define TIMECYCLE_H

#include "raylib.h"
#include <time.h>

typedef struct s_time
{
	time_t nonformated_time;
	struct tm *time_info;
	int secondes;
	int minutes;
	int hours;
	float time;
} t_time;

typedef struct s_sky_keyframe {
    float hour;         // heure normalisée 0..24
    Color top;          // couleur zénith
    Color horizon;      // couleur horizon
    Color sun_tint;     // teinte du soleil à cette heure
    float sun_intensity; // 0..1
    float ambient;      // 0..1 (luminosité globale scène)
} t_sky_keyframe;

typedef struct s_sun
{
	float radius;
	Vector2 center;
	float angle;
} t_sun;

typedef struct s_cloud
{
	Vector2 pos;
	float size;
	float speed_x;
	float speed_y;
} t_cloud;

typedef struct s_smoke_particle
{
	Vector2 position;
	Vector2 velocity;
	float size;
	float alpha;
	float wobble;
	bool active;
} t_smoke_particle;

typedef struct s_rain_drop
{
	Vector2 pos;
	float speed;
	float length;
} t_rain_drop;

typedef struct s_weather
{
	bool fog_active;
	t_cloud fog[FOG_CLOUDS_COUNT];

	bool smoke_active;
	t_smoke_particle smoke[MAX_SMOKE_PARTICLES];
	Vector2 smoke_origin;
	bool rain_active;
	t_rain_drop rain[MAX_RAIN_DROPS];
	Sound rain_sound;
	bool thunder_active;
	float thunder_timer;
	bool lightning_flash;
	bool lightning_draw;
	Sound thunder_sound;
	bool thunder_sound_loaded;
	float day_night_light;
} Weather;

void sleep_sec(double sec);
void InitTime(t_time *times, t_sun *sun, Screen screen);
void UpdateTime(t_time *time, float dt);
void UpdateSun(t_sun *sun, t_time time, Screen screen);
void DrawTime(t_time time, Screen screen);
void DrawSky(t_time time, Screen screen, t_sun sun);
void DrawSun(t_sun sun);
float GetAmbientLight(t_time time);

#endif
