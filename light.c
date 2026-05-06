#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define SCREEN_WIDTH 900
#define SCREEN_HEIGHT 700

void setLight(Vector2 pos)
{
	Vector2 size = {50, 20};
	int i = 0;
	int j = 0;
	static bool light_on = false;

	if (IsKeyPressed(KEY_L))
		light_on = !light_on;
	DrawRectangleRounded((Rectangle){pos.x, pos.y, size.x, size.y}, 5.0f, 10, GRAY);
	i = pos.x;
	j = pos.x + size.x;
	int opacity = 110;
	for (int y = pos.y + size.y; y < pos.y + 100; y++)
	{
		if (opacity < 1)
			opacity = 1;
		if (light_on)
		{
			DrawRectangleRounded((Rectangle){pos.x, pos.y, size.x, size.y}, 5.0f, 10, (Color){233, 202, 102, 50});
			DrawLine(i, y, j, y, (Color){233, 202, 102, opacity});
		}
		i -= 1;
		j += 1;
		opacity -= 2;
	}
}

int main()
{
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Jiro");

	while (!WindowShouldClose())
	{

		BeginDrawing();
		ClearBackground(BLACK);

		setLight((Vector2) {600, 400});

		EndDrawing();
	}
	CloseWindow;
}
