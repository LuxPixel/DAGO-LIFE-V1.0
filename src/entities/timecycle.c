#include "../../includes/dlf.h"

void InitTimeCycle(t_time *times, /*t_sky *sky,*/ t_sun *sun, int screen_width, int screen_height)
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

	//sky->value = 1.0f - fabsf((times->time - 12.0f) / 12.0f);

	sun->radius = (screen_width * 0.70f) > (screen_height * 0.90f) ? screen_height * 0.90f : screen_width * 0.70f;
	sun->center = (Vector2){screen_width / 2, screen_height};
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
			if (time->hours > 23)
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
	if (time->time >= 24.0f)
		time->time = 0.0f;
}
/*
void UpdateSky(t_time *time, t_sky *sky)
{
	sky->value = 1.0f - fabsf((time->time - 12.0f) / 12.0f);
}*/

void DrawTime(t_time time)
{
    	const int fontSize = 30;
        const char *timeText = TextFormat("%02d:%02d", time.hours, time.minutes);
	int textWidth = MeasureText(timeText, fontSize);
	int padding = 10;
	int boxWidth = textWidth + 2 * padding;
	int boxHeight = fontSize + 10;
			    
	int posX = 10; // Marge à gauche
	int posY = GetScreenHeight() - boxHeight - 10; // Marge en bas				   //
	
	// Rectangle de fond légèrement transparent pour meilleure lisibilité
	DrawRectangleRec((Rectangle){posX, posY, boxWidth, boxHeight}, (Color){0, 0, 0, 150});
	
	// Bordure du rectangle
        DrawRectangleLinesEx((Rectangle){posX, posY, boxWidth, boxHeight}, 2.0f, RAYWHITE);
			
	// Texte centré dans le rectangle
	DrawText(timeText, posX + (boxWidth - textWidth)/2, posY + 5, fontSize, RAYWHITE);
}

void DrawSky(t_time time/*, t_sky sky*/)
{
	Color sky_top, sky_bottom;

	if (time.time < 6.0f) // NIGHT TO DAWN
	{
		sky_top = ColorFromHSV(220, 0.4f, 0.1f + 0.15f * (time.time / 6.0f));
		sky_bottom = ColorFromHSV(230, 0.5f, 0.5f + 0.25f * (time.time / 6.0f));
	}
	else if (time.time <= 18.0f) // DAYTIME
	{
		float day_factor = (time.time - 6.0f) / 12.0f;
		sky_top = ColorFromHSV(210, 0.6f, 0.6f + 0.3f * sinf(day_factor * PI));
		sky_bottom = ColorFromHSV(205, 0.5f, 0.7f + 0.2f * sinf(day_factor * PI));
	}
	else // DUSK TO NIGHT
	{
		float dusk_factor = (time.time - 18.0f) / 6.0f;
		sky_top = ColorFromHSV(10, 0.8f, 0.3f + 0.4f * (1.0f - dusk_factor));   // warm orange to dark
		sky_bottom = ColorFromHSV(20, 0.9f, 0.2f + 0.5f * (1.0f - dusk_factor));
	}

	DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), sky_top, sky_bottom);
}

void	UpdateSun(t_sun *sun, t_time time, int screen_width, int screen_height)
{
    float a = atanf((screen_height / 2) / (screen_width / 2));
    float angle_start = -PI + a;
    float angle_end = -(2 * PI) - a;

    float t = time.time / 24.0f;
    sun->angle = angle_start + t * (angle_end - angle_start);
}

void DrawSun(t_sun sun)
{
	Vector2 sun_pos = {	
        	sun.center.x + sun.radius * cosf(sun.angle),
        	sun.center.y - sun.radius * sinf(sun.angle)
	};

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
