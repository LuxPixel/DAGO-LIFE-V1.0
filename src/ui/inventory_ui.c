#include "../../includes/dlf.h"

void InitInventoryUI(Inventory *inv)
{
	if (FileExists("assets/images/inventory.png"))
		inv->slot_texture = LoadTexture("assets/images/inventory.png");
	else
		inv->slot_texture = (Texture2D){0};
}

void	UpdateInventoryUI(Inventory *inv, Settings *settings)
{
	if (IsKeyPressed(settings->key_inventory))
		inv->ui_open = !inv->ui_open;
}

static void DrawSlotGrid(const Inventory *inv, int start_x, int start_y)
{
	int slot_size;
	int padding;
	int cols;
	int i;
	int x;
	int y;
	const Item *item;

	slot_size = 64;
	padding = 5;
	cols = 5;
	i = 0;
	while (i < inv->capacity)
	{
		x = start_x + (i % cols) * (slot_size + padding);
		y = start_y + (i / cols) * (slot_size + padding);
		if (inv->slot_texture.id > 0)
			DrawTextureEx(inv->slot_texture, (Vector2){x, y}, 0,
						  (float)slot_size / inv->slot_texture.width, RAYWHITE);
		else
			DrawRectangle(x, y, slot_size, slot_size,
						  (Color){60, 60, 60, 200});
		DrawRectangleLinesEx((Rectangle){x, y, slot_size, slot_size},
							 1, (Color){100, 100, 100, 255});
		i++;
	}
	item = inv->items;
	i = 0;
	while (item && i < inv->capacity)
	{
		x = start_x + (i % cols) * (slot_size + padding);
		y = start_y + (i / cols) * (slot_size + padding);
		if (item->image.id > 0)
		{
			DrawTextureEx(item->image,
						  (Vector2){x + (slot_size - item->image.width) / 2,
									y + (slot_size - item->image.height) / 2},
						  0, 1.0f, RAYWHITE);
		}
		else
		{
			DrawText(item->name, x + 4, y + 4, 10, WHITE);
		}
		if (item->quantity > 1)
			DrawText(TextFormat("x%d", item->quantity),
					 x + slot_size - 25, y + slot_size - 14, 12, YELLOW);
		item = item->next;
		i++;
	}
}

void DrawInventoryUI(const Inventory *inv)
{
	int sw;
	int sh;
	int panel_w;
	int panel_h;
	int px;
	int py;

	if (!inv->ui_open)
		return;
	sw = GetScreenWidth();
	sh = GetScreenHeight();
	panel_w = 370;
	panel_h = 300;
	px = (sw - panel_w) / 2;
	py = (sh - panel_h) / 2;
	DrawRectangle(0, 0, sw, sh, (Color){0, 0, 0, 120});
	DrawRectangleRounded((Rectangle){px, py, panel_w, panel_h},
						 0.05f, 8, (Color){40, 40, 50, 230});
	DrawRectangleRoundedLinesEx((Rectangle){px, py, panel_w, panel_h},
								0.05f, 8, 2, GOLD);
	DrawText("INVENTAIRE", px + panel_w / 2 - MeasureText("INVENTAIRE", 24) / 2, py + 10, 24, GOLD);
	DrawText(TextFormat("Objets: %d/%d", inv->nb_items, inv->capacity),
			 px + 15, py + 40, 16, LIGHTGRAY);
	DrawSlotGrid(inv, px + 15, py + 65);
	DrawText("Fermer l'inventaire avec la touche assignée", px + panel_w - 280, py + panel_h - 20,
		12, GRAY);
}

void UnloadInventoryUI(Inventory *inv)
{
	if (inv->slot_texture.id > 0)
		UnloadTexture(inv->slot_texture);
}
