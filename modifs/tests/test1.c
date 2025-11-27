/*
 *	Test de l'ecran d'acceuil. :/ (TEST N1) 
 */

#include "test_utils.h"

static void Display_Button(const int x, const int y)
{
	DrawRectangle(x, y, 200, 50, (Color) {50, 50, 50, 255});
}

void	Display_menu()
{
	BeginDrawing();
	
	Display_Button(550, 350);

	Display_Button(550, 420);

	Display_Button(550, 490);

	EndDrawing();	
}
