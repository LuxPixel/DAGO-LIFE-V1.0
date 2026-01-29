#include "include/raylib.h"

int main()
{
	const int screen_width = 800;
	const int screen_height = 600;
	InitWindow(screen_width, screen_height, "minimap");

	float loc_x = screen_width - 100 - (512 * 0.1);
	float loc_y = screen_height - 50 - (512 * 0.1);

	Color loc_color = WHITE;

	Texture2D loc_tex = LoadTexture("loc.png");

	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		if (IsKeyDown(KEY_LEFT))
			loc_x += 1;
		if (IsKeyDown(KEY_RIGHT))
			loc_x -= 1;

		loc_color.a = (loc_x > (float)screen_width / 2) ? 255 - (loc_x - ((float)screen_width / 2)) : 255 - (loc_x - ((float)screen_width / 2)) * (-1);

		BeginDrawing();
		ClearBackground(BLACK);
		DrawLine(screen_width / 2, screen_height - 75, screen_width / 2, screen_height - 25, GREEN);
		DrawLine(100, screen_height - 50, screen_width - 100, screen_height - 50, RED);
		DrawTextureEx(loc_tex, (Vector2){loc_x, loc_y}, 0, 0.1, loc_color);
		EndDrawing();
	}
	UnloadTexture(loc_tex);
	CloseWindow();
}
