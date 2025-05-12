/*
 *	Test de l'ecran d'acceuil. :/ (TEST N1) 
 */

#include "test_utils.h"

bool Handling_event()
{
	int x = GetMouseX();
	int y = GetMouseY();

	printf("%d et %d\n", x, y);

	if (x > 550 && x < 750 && y > 350 && y < 400)
	{
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			return (true);
		}
		return (false);
	}
}

static void Display_Button(const int x, const int y, const char *str)
{
	DrawRectangle(x, y, 200, 50, (Color) {50, 50, 50, 255});
	DrawText(str, x + 20, y + 10, 20, (Color) {255, 255 ,255, 255});
}

void	Display_menu()
{

	Display_Button(550, 350, "HILALAO");

	Display_Button(550, 420, "FIKIRANA");

	Display_Button(550, 490, "HIALA");

}
