#include "keypress_dlf.h"
#include "raylib.h"
#include <string.h>

void	run(void)
{
	char	*print_key;

	InitWindow(800, 450, "DLF");
	print_key = malloc(2);
	print_key[0] = '\0';
	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		get_touch(print_key);
		BeginDrawing();
		ClearBackground(RAYWHITE);
		DrawText("press 1 for Up :", 190, 120, 20, GRAY);
		DrawText("press 2 for Down :", 190, 140, 20, GRAY);
		DrawText("press 3 for Left :", 190, 160, 20, GRAY);
		DrawText("press 4 for right :", 190, 180, 20, GRAY);
		DrawText(print_key, 190, 220, 30, DARKBLUE);
		DrawText("Appuie sur ENTREE pour valider.", 190, 300, 20, GRAY);
		EndDrawing();
	}
	CloseWindow();
}
