#include "include/raylib.h"

int main()
{
	const int screenWidth = 800;
	const int screenHeight = 600;
	InitWindow(screenWidth, screenHeight, "minimap");

	float loc_x = screenWidth - 100 - (512 * 0.1);
	float loc_y = screenHeight - 50 - (512 * 0.1);

	Color loc_color = WHITE;

	Texture2D loc_tex = LoadTexture("loc.png");

	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		if (IsKeyDown(KEY_LEFT)) loc_x += 1;
		if (IsKeyDown(KEY_RIGHT)) loc_x -= 1;

		loc_color.a = (loc_x > (float)screenWidth / 2) ? 255 - (loc_x - ((float)screenWidth / 2)) : 255 - (loc_x - ((float)screenWidth / 2)) * (-1);

		BeginDrawing();
			ClearBackground(BLACK);
			DrawLine(screenWidth / 2, screenHeight - 75, screenWidth / 2, screenHeight - 25, GREEN);
			DrawLine(100, screenHeight - 50, screenWidth - 100, screenHeight - 50, RED);
			DrawTextureEx(loc_tex, ( Vector2 ) { loc_x, loc_y }, 0, 0.1, loc_color);
		EndDrawing();
	}
	UnloadTexture(loc_tex);
	CloseWindow();
}
