#include "test_utils.h"

int main(void)
{
	const int screenWidth = 800;
	const int screenHeight = 600;

	InitWindow(screenWidth, screenHeight, "TESTERS");

	while (!WindowShouldClose())
	{
		// Appel des fonctions qui doivent être tésté

		BeginDrawing();
		ClearBackground(BLACK);
		EndDrawing();
	}
	CloseWindow();
}
