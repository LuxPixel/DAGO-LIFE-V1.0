#include "../../includes/dlf.h"

void InitMissions(MissionList *ml)
{
	memset(ml, 0, sizeof(MissionList));
	ml->count = 3;
	ml->ui_open = false;
	ml->missions[0] = (Mission){1, "Collecteur de Vary",
								  "Collectez 3 Vary et 1 Hena", false, 1000, 1, 3};
	ml->missions[1] = (Mission){2, "Marchand ambulant",
								  "Achetez 5 objets differents", false, 500, 0, 5};
	ml->missions[2] = (Mission){3, "Explorateur",
								  "Parcourez toute la carte", false, 750, 0, 0};
}

void CheckMissionProgress(MissionList *ml, Inventory *inv,
						  int *money)
{
	int i;
	Item *item;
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
						total_items += item->quantity;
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

void	UpdateMissionStatus(MissionList *ml, Settings *settings)
{
	if (IsKeyPressed(settings->key_mission))
		ml->ui_open = !ml->ui_open;
}

void DrawMissionStatus(const MissionList *ml)
{
	int i, y;
	int sw = GetScreenWidth();
	int sh = GetScreenHeight();

	if (!ml->ui_open)
		return;

	int panel_w = (sw < 500) ? sw - 40 : 400;
	int panel_h = 50 + ml->count * 60;
	int px = (sw - panel_w) / 2;
	int py = (sh < panel_h + 120) ? 20 : 60;   // marge si petit écran

	DrawRectangle(0, 0, sw, sh, (Color){0, 0, 0, 120});

	DrawRectangleRounded((Rectangle){px, py, panel_w, panel_h},
						 0.05f, 8, (Color){40, 40, 50, 230});
	DrawRectangleRoundedLinesEx((Rectangle){px, py, panel_w, panel_h},
								0.05f, 8, 2, GOLD);

	DrawText("MISSIONS",
			 px + panel_w / 2 - MeasureText("MISSIONS", 24) / 2,
			 py + 10, 24, GOLD);

	i = 0;
	y = py + 45;
	while (i < ml->count)
	{
		Color c = ml->missions[i].completed ? GREEN : WHITE;
		DrawText(TextFormat("%s %s",
							ml->missions[i].completed ? "[x]" : "[ ]",
							ml->missions[i].name),
				 px + 15, y, 16, c);
		DrawText(ml->missions[i].description,
				 px + 35, y + 20, 12, LIGHTGRAY);
		DrawText(TextFormat("Recompense: %d Ar", ml->missions[i].reward),
				 px + 35, y + 35, 11, YELLOW);
		y += 60;
		i++;
	}
	DrawText("[Missions] Fermer", px + panel_w - 130, py + panel_h - 20,
			 12, GRAY);
}
