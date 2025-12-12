#include "test_utils.h"

int main(void)
{
	t_time	time;
	t_sky 	sky;
	t_sun	sun;

	const int screenWidth = 800;
	const int screenHeight = 600;

	InitTimeCycle(&time, &sky, &sun);
	InitWindow(screenWidth, screenHeight, "TESTERS");

	while (!WindowShouldClose())
	{
		// Appel des fonctions qui doivent être tésté
		UpdateTime(&time);
		UpdateSky(&time, &sky);
		printf("%d h : %d m : %d s\n", time.hours, time.minutes, time.secondes);
		BeginDrawing();
		ClearBackground(BLACK);
		DrawSky(sky);
		// DrawSun(&sun);
		DrawTime(time);
		EndDrawing();
	}
	CloseWindow();
}
