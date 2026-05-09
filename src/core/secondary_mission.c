#include "../../includes/dlf.h"

void InitMissions(t_mission_list *ml)
{
	memset(ml, 0, sizeof(t_mission_list));
	ml->count = 3;
	ml->ui_open = false;
	ml->missions[0] = (t_mission){1, "Collecteur de Vary",
								  "Collectez 3 Vary et 1 Hena", false, 1000, 1, 3};
	ml->missions[1] = (t_mission){2, "Marchand ambulant",
								  "Achetez 5 objets differents", false, 500, 0, 5};
	ml->missions[2] = (t_mission){3, "Explorateur",
								  "Parcourez toute la carte", false, 750, 0, 0};
}

void CheckMissionProgress(t_mission_list *ml, t_inventory *inv,
						  int *money)
{
	int i;
	t_inv_item *item;
	int total_items;

	i = 0;
	while (i < ml->count)
	{
		if (!ml->missions[i].completed)
		{
			if (ml->missions[i].id == 1)
			{
				item = inv->items;
				total_items = 0;
				while (item)
				{
					if (item->id == 1)
						total_items += item->quantite;
					item = item->next;
				}
				if (total_items >= ml->missions[i].required_quantity)
				{
					ml->missions[i].completed = true;
					*money += ml->missions[i].reward;
				}
			}
			else if (ml->missions[i].id == 2)
			{
				if (inv->nb_items >= 5)
				{
					ml->missions[i].completed = true;
					*money += ml->missions[i].reward;
				}
			}
		}
		i++;
	}
}

void DrawMissionStatus(t_mission_list *ml, Settings *settings, int vw, int vh)
{
    int panel_w = vw * 0.28f;   // ~540px sur 1920
    int panel_h = vh * 0.06f + ml->count * (int)(vh * 0.065f);
    int px = (vw - panel_w) / 2;
    int py = (int)(vh * 0.06f);
	int i;
	int y;
	Color c;

	if (IsKeyPressed(settings->key_mission))
		ml->ui_open = !ml->ui_open;
	if (!ml->ui_open)
		return;
    DrawRectangle(0, 0, vw, vh, (Color){0, 0, 0, 120});
	DrawRectangleRounded((Rectangle){px, py, panel_w, panel_h},
						 0.05f, 8, (Color){40, 40, 50, 230});
	DrawRectangleRoundedLinesEx((Rectangle){px, py, panel_w, panel_h},
								0.05f, 8, 2, GOLD);
	DrawText("MISSIONS", px + panel_w / 2 - MeasureText("MISSIONS", 24) / 2, py + 10, 24, GOLD);
	i = 0;
	y = py + 45;
	while (i < ml->count)
	{
		if (ml->missions[i].completed)
			c = GREEN;
		else
			c = WHITE;
		DrawText(TextFormat("%s %s", ml->missions[i].completed ? "[x]" : "[ ]", ml->missions[i].nom),
				 px + 15, y, 16, c);
		DrawText(ml->missions[i].description,
				 px + 35, y + 20, 12, LIGHTGRAY);
		DrawText(TextFormat("Recompense: %d Ar",
							ml->missions[i].reward),
				 px + 35, y + 35, 11, YELLOW);
		y += 60;
		i++;
	}
	DrawText("[Missions] Fermer", px + panel_w - 130, py + panel_h - 20,
		12, GRAY);
}
