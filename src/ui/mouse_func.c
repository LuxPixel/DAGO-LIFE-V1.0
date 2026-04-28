#include "../../includes/dlf.h"

// change la selection à partir du souris
void ChangeSelect(Vector2 mouse_pos, const t_button buttons[], int btn_count, int *selected_button)
{
	for (int i = 0; i < btn_count; i++)
	{
		if (CheckCollisionPointRec(mouse_pos, buttons[i].rect))
		{
			*selected_button = i;
			break;
		}
	}
}

// Vérifie quand le bouton gauche du souris est préssé
int MousePressed(Vector2 mouse_pos, const t_button buttons[], int btn_count)
{
	if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		return (-1);
	for (int i = 0; i < btn_count; i++)
	{
		if (CheckCollisionPointRec(mouse_pos, buttons[i].rect))
			return i;
	}
	return (-1);
}