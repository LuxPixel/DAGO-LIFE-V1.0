#include "test_utils.h"

int main(void)
{
	t_time time;
	const int screenWidth = 800;
	const int screenHeight = 600;

	InitTime(&time); // Initialisation de time
	InitWindow(screenWidth, screenHeight, "TESTERS");

	while (!WindowShouldClose())
	{
		// Appel des fonctions qui doivent être tésté
		UpdateTime(&time);
		printf("%d h : %d m : %d s\n", time.heures, time.minutes, time.secondes);
	}
	CloseWindow();
}
