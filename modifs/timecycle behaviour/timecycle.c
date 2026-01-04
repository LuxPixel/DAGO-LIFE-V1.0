/*
 *	Test TimeCYCLE :/ (TEST N1) 
 */

#include "timecycle.h"

// void sleep_sec(double sec)
// {
// 	struct timespec ts;
// 	ts.tv_sec = (time_t)sec;
// 	ts.tv_nsec = (long)((sec - ts.tv_sec) * 1e9);
// 	nanosleep(&ts, NULL);
// }

void	InitTimeCycle(t_time *times, t_sky *sky, t_sun *sun)
{
	time(&times->nonformated_time);
	times->elapsed_second = localtime(&times->nonformated_time);
	strftime(times->h, sizeof(times->h), "%H", times->elapsed_second);
	strftime(times->min, sizeof(times->min), "%M", times->elapsed_second);
	strftime(times->sec, sizeof(times->sec), "%S", times->elapsed_second);
	times->secondes = atoi(times->sec);
	times->minutes = atoi(times->min);
	times->hours = atoi(times->h);
	times->time = times->hours + ((float)times->minutes / 60) + ((float)times->secondes / 3600);
	printf("time : %0.2f\n", times->time);

	sky->value = 1.0f - fabsf((times->time - 12.0f) / 12.0f);

	sun->radius = 500.0f;
    sun->center = (Vector2){ 800 / 2, 600 };
    sun->angle = 0.0f;
    sun->speed = 0.01f;
}

void	UpdateTime(t_time *time, float dt)
{
	// sleep_sec(1.0 / 6.0);
	time->secondes += 1;
	if (time->secondes >= 60) {
		if (time->minutes >= 59) {
			time->hours += 1;
			time->minutes = 0;
			if (time->hours > 23) {
				time->hours = 0;
			}
		}
		time->minutes += 1;
		time->secondes = 0;
	}
	time->time = time->hours + ((float)time->minutes / 60) + ((float)time->secondes / 3600);
	printf("time : %0.2f\n", time->time);
	if (time->time >= 24.0f) time->time = 0.0f;
}

void UpdateSky(t_time *time, t_sky *sky)
{
	sky->value = 1.0f - fabsf((time->time - 12.0f) / 12.0f);
	printf("value : %0.2f\n", sky->value);
}

void	DrawTime(t_time time)
{
	DrawText(TextFormat("%0.2d:%0.2d", time.hours, time.minutes), 20, 20, 30, RAYWHITE);
}

void	DrawSky(t_sky sky)
{
	Color sky_top = ColorFromHSV(209, 1, sky.value); // hue:0...360 // S/V: 0...1
	Color sky_bottom = ColorFromHSV(205, 0.6, sky.value);

	DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), sky_top, sky_bottom);
}

void	DrawSun(t_sun *sun)
{
	sun->angle += sun->speed;
	if (sun->angle > PI) sun->angle = 0.0f;
	Vector2 sun_pos = {
		sun->center.x + sun->radius * cosf(sun->angle),
		sun->center.y - sun->radius * sinf(sun->angle)
	};

	DrawCircleV(sun_pos, 30, YELLOW);
}
