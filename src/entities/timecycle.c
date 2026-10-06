#include "../../includes/dlf.h"

void InitTime(t_time *times, t_sun *sun, Screen screen)
{
	time(&times->nonformated_time);
	times->time_info = localtime(&times->nonformated_time);
	times->secondes = times->time_info->tm_sec;
	times->minutes = times->time_info->tm_min;
	times->hours = times->time_info->tm_hour;
	times->time = 0.0f;

	sun->radius = (screen.width * 0.70f) > (screen.height * 0.90f) ? screen.height * 0.90f : screen.width * 0.70f;
	sun->center = (Vector2){screen.width / 2, screen.height};
	sun->angle = 0.0f;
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
			if (time->hours > TIME_FORMAT - 1)
			{
				time->hours = 0;
			}
		}
		else
		{
			time->minutes += 1;
		}
		time->secondes = 0;
	}
	time->time = time->hours + ((float)time->minutes / 60) + ((float)time->secondes / 3600);
	if (time->time >= TIME_FORMAT)
		time->time = 0.0f;
}

void DrawTime(t_time time, Screen screen)
{
	const int font_size = 30;
	const char *time_text = TextFormat("%02d:%02d", time.hours, time.minutes);
	int text_width = MeasureText(time_text, font_size);
	int padding = 10;
	int box_width = text_width + 2 * padding;
	int box_height = font_size + 10;

	int pos_x = 10;
	int pos_y = screen.height - box_height - 10;

	DrawRectangleRec((Rectangle){pos_x, pos_y, box_width, box_height},
					 (Color){0, 0, 0, 150});
	DrawRectangleLinesEx((Rectangle){pos_x, pos_y, box_width, box_height},
						 2.0f, RAYWHITE);
	DrawText(time_text, pos_x + (box_width - text_width) / 2,
			 pos_y + 5, font_size, RAYWHITE);
}

void DrawSky(t_time time, Screen screen)
{
	Color sky_top, sky_bottom;

	if (time.time < 6.0f)
	{
		sky_top = ColorFromHSV(220, 0.4f, 0.1f + 0.15f * (time.time / 6.0f));
		sky_bottom = ColorFromHSV(230, 0.5f, 0.5f + 0.25f * (time.time / 6.0f));
	}
	else if (time.time <= 18.0f)
	{
		float day_factor = (time.time - 6.0f) / 12.0f;
		sky_top = ColorFromHSV(210, 0.6f, 0.6f + 0.3f * sinf(day_factor * PI));
		sky_bottom = ColorFromHSV(205, 0.5f, 0.7f + 0.2f * sinf(day_factor * PI));
	}
	else
	{
		float dusk_factor = (time.time - 18.0f) / 6.0f;
		sky_top = ColorFromHSV(10, 0.8f, 0.3f + 0.4f * (1.0f - dusk_factor)); // warm orange to dark
		sky_bottom = ColorFromHSV(20, 0.9f, 0.2f + 0.5f * (1.0f - dusk_factor));
	}

	DrawRectangleGradientV(0, 0, screen.width, screen.height, sky_top, sky_bottom);
}

void UpdateSun(t_sun *sun, t_time time, Screen screen)
{
	float a = atanf((screen.height / 2) / (screen.width / 2));
	float angle_start = -PI + a;
	float angle_end = -(2 * PI) - a;

	float t = time.time / 24.0f;
	sun->angle = angle_start + t * (angle_end - angle_start);
}

void DrawSun(t_sun sun)
{
	Vector2 sun_pos = {
		sun.center.x + sun.radius * cosf(sun.angle),
		sun.center.y - sun.radius * sinf(sun.angle)};

	const int glow_layers = 5;
	const float max_radius = 60.0f;
	const Color sun_color = (Color){255, 210, 50, 255};

	for (int i = glow_layers; i > 0; i--)
	{
		float layer_radius = max_radius * (i / (float)glow_layers);
		float alpha = 30 * (i / (float)glow_layers);
		Color glow_color = (Color){sun_color.r, sun_color.g, sun_color.b, (unsigned char)alpha};
		DrawCircleV(sun_pos, layer_radius, glow_color);
	}

	DrawCircleV(sun_pos, 30, sun_color);
	DrawCircleV(sun_pos, 30, (Color){255, 255, 255, 150});
}
