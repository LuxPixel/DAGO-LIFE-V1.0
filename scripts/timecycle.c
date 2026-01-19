#include "../includes/dlf.h"

// Initialize bubbles of a cloud
static void InitBulles(t_cloud *cloud)
{
	for (int i = 0; i < BULLES_PER_CLOUDS; i++)
	{
		cloud->bulles[i].offset.x = GetRandomValue(-60, 60);
		cloud->bulles[i].offset.y = GetRandomValue(-40, 40);
		cloud->bulles[i].size = GetRandomValue(15, 50);
		cloud->bulles[i].alpha = ((float)GetRandomValue(3, 7)) / 10.0f;
	}
}

void	InitClouds(t_cloud *cloud, int nb, float min_speed, float max_speed, int  screen_width, int screen_height)
{
	for (int i = 0; i < nb; i++)
	{
		cloud[i].pos = (Vector2){GetRandomValue(0, screen_width), GetRandomValue(50,
																	screen_height / 2)};
		cloud[i].speedX = ((float)GetRandomValue((int)(min_speed * 100), (int)(max_speed * 100))) / 100.0f;
		cloud[i].speedY = ((float)GetRandomValue(-1, 1)) / 50.0f;
		InitBulles(&cloud[i]);
	}
}

void	UpdateClouds(t_cloud *cloud, int nb, int screen_width, int screen_height)
{
	for (int i = 0; i < nb; i++)
	{
		cloud[i].pos.x += cloud[i].speedX;
		cloud[i].pos.y += cloud[i].speedY;

		// Bubble alpha breathing and slight Y offset variation
		for (int j = 0; j < BULLES_PER_CLOUDS; j++)
		{
			cloud[i].bulles[j].alpha += ((float)GetRandomValue(-1, 1)) / 200.0f;

			if (cloud[i].bulles[j].alpha < 0.2f)
				cloud[i].bulles[j].alpha = 0.2f;
			if (cloud[i].bulles[j].alpha > 0.7f)
				cloud[i].bulles[j].alpha = 0.7f;

			cloud[i].bulles[j].offset.y += ((float)GetRandomValue(-1, 1)) / 20.0f;
		}

		// Wrapping around screen edges
		if (cloud[i].pos.x > screen_width + 60)
			cloud[i].pos.x = -60;
		if (cloud[i].pos.x < -60)
			cloud[i].pos.x = screen_width + 60;
		if (cloud[i].pos.y > screen_height / 2)
			cloud[i].pos.y = screen_height / 2;
		if (cloud[i].pos.y < 50)
			cloud[i].pos.y = 50;
	}
}

void	DrawClouds(t_cloud *cloud, int nb)
{
	for (int i = 0; i < nb; i++)
	{
		for (int j = 0; j < BULLES_PER_CLOUDS; j++)
		{
			Vector2 pos_bulle = {cloud[i].pos.x + cloud[i].bulles[j].offset.x,
								 cloud[i].pos.y + cloud[i].bulles[j].offset.y};
			DrawCircleV(pos_bulle, cloud[i].bulles[j].size, Fade(LIGHTGRAY, cloud[i].bulles[j].alpha));
		}
	}
}

void InitTimeCycle(t_time *times, t_sky *sky, t_sun *sun, int screen_width, int screen_height)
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
	// printf("time : %0.2f\cloud", times->time);

	sky->value = 1.0f - fabsf((times->time - 12.0f) / 12.0f);

	sun->radius = screen_width * 0.63;
	sun->center = (Vector2){screen_width / 2, screen_height};
	sun->angle = 0.0f;
	sun->speed = 0.01f;
}

void UpdateTime(t_time *time, float dt)
{
	time->secondes += 60 * dt;
	if (time->secondes >= 60)
	{
		if (time->minutes >= 59)
		{
			time->hours += 1;
			time->minutes = 0;
			if (time->hours > 23)
			{
				time->hours = 0;
			}
		}
		time->minutes += 1;
		time->secondes = 0;
	}
	time->time = time->hours + ((float)time->minutes / 60) + ((float)time->secondes / 3600);
	// printf("time : %0.2f\cloud", time->time);
	if (time->time >= 24.0f)
		time->time = 0.0f;
}

void UpdateSky(t_time *time, t_sky *sky)
{
	sky->value = 1.0f - fabsf((time->time - 12.0f) / 12.0f);
	// printf("value : %0.2f\cloud", sky->value);
}

void DrawTime(t_time time)
{
	DrawText(TextFormat("%0.2d:%0.2d", time.hours, time.minutes), 10, GetScreenHeight() - 30, 30, RAYWHITE);
}

void DrawSky(t_sky sky)
{
	Color sky_top = ColorFromHSV(209, 1, sky.value); //  hue:0...360 // S/V: 0...1
	Color sky_bottom = ColorFromHSV(205, 0.6, sky.value);

	DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), sky_top, sky_bottom);
}

void DrawSun(t_sun *sun)
{
	sun->angle -= sun->speed;
	if (sun->angle > PI)
		sun->angle = 0.0f;
	Vector2 sun_pos = {
		sun->center.x + sun->radius * cosf(sun->angle),
		sun->center.y - sun->radius * sinf(sun->angle)};

	DrawCircleV(sun_pos, 30, YELLOW);
}
