#include "test_utils.h"

int main(void)
{
	const int screenWidth = 800;
	const int screenHeight = 600;
	bool clicked = false;

	InitWindow(screenWidth, screenHeight, "TESTERS");

	clicked = Handling_event();

	Image bg_image_light = LoadImage("src/assets/images/tana_light.jpeg");
  Texture2D home_bg_light = LoadTextureFromImage(bg_image_light); 
	UnloadImage(bg_image_light);

	Image bg_image_dark = LoadImage("src/assets/images/tana_dark.jpeg");
	Texture2D home_bg_dark = LoadTextureFromImage(bg_image_dark);
	UnloadImage(bg_image_dark);

	if (home_bg_light.id == 0) {
    TraceLog(LOG_ERROR, "Erreur : l'image n'a pas pu être chargée !");
	}

	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		printf("%d", clicked);
		BeginDrawing();
		// Appel des fonctions qui doivent être tésté
	
		ClearBackground(RAYWHITE);

		if (clicked)
		{
			DrawTexturePro(
    		home_bg_dark,     
    		(Rectangle){0, 0, home_bg_dark.width, home_bg_dark.height}, 
    		(Rectangle){0, 0, screenWidth, screenHeight},
    		(Vector2){0, 0},                          
    		0.0f,                                     
    		WHITE
			);
		}
		else
		{
			DrawTexturePro(
    		home_bg_light,     
    		(Rectangle){0, 0, home_bg_light.width, home_bg_light.height}, 
    		(Rectangle){0, 0, screenWidth, screenHeight},
    		(Vector2){0, 0},                          
    		0.0f,                                     
    		WHITE
			);	
		}

		Display_menu();

		EndDrawing();
	}
	UnloadTexture(home_bg_light);
	UnloadTexture(home_bg_dark);
	CloseWindow();
}
