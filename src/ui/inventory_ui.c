#include "../../includes/dlf.h"

void InitInventoryUI(Inventory *inv)
{
	if (FileExists("assets/images/inventory.png"))
		inv->slot_texture = LoadTexture("assets/images/inventory.png");
	else
		inv->slot_texture = (Texture2D){0};
}

void UpdateInventoryUI(Inventory *inv, Settings *settings)
{
	if (IsKeyPressed(settings->key_inventory))
		inv->ui_open = !inv->ui_open;
}

static void DrawSlotGrid(const Inventory *inv, int start_x, int start_y,
						 int slot_size, int padding, int cols, int font_size)
{
	int i, x, y;
	const Item *item;

	i = 0;
	while (i < inv->capacity)
	{
		x = start_x + (i % cols) * (slot_size + padding);
		y = start_y + (i / cols) * (slot_size + padding);
		if (inv->slot_texture.id > 0)
			DrawTextureEx(inv->slot_texture, (Vector2){x, y}, 0,
						  (float)slot_size / inv->slot_texture.width, RAYWHITE);
		else
			DrawRectangle(x, y, slot_size, slot_size, (Color){60, 60, 60, 200});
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
			DrawText(item->name, x + 4, y + 4, font_size - 6, WHITE);
		}
		if (item->quantity > 1)
			DrawText(TextFormat("x%d", item->quantity),
					 x + slot_size - 25, y + slot_size - font_size, font_size - 8, YELLOW);
		item = item->next;
		i++;
	}
}

void DrawInventoryUI(const Inventory *inv)
{
	int sw, sh;
	int panel_w, panel_h;
	int px, py;
	int slot_size, padding, cols, font_size, title_size, sub_size;

	if (!inv->ui_open)
		return;

	sw = GetScreenWidth();
	sh = GetScreenHeight();

	// --- Fullscreen only : proportions basées sur l'écran ---
	cols = 5;
	// slot_size : ~8% de la largeur, clamp
	slot_size = (int)(sw * 0.06f);
	if (slot_size < 40)  slot_size = 40;
	if (slot_size > 96)  slot_size = 96;

	padding = slot_size / 12;
	if (padding < 4) padding = 4;

	font_size  = slot_size / 4;
	if (font_size < 10) font_size = 10;
	title_size = slot_size / 2;
	if (title_size < 18) title_size = 18;
	sub_size   = title_size - 8;
	if (sub_size < 12) sub_size = 12;

	int rows = (inv->capacity + cols - 1) / cols;
	panel_w = cols * (slot_size + padding) + padding * 2;
	panel_h = 100 + rows * (slot_size + padding) + 30;

	px = (sw - panel_w) / 2;
	py = (sh - panel_h) / 2;

	DrawRectangle(0, 0, sw, sh, (Color){0, 0, 0, 120});
	DrawRectangleRounded((Rectangle){px, py, panel_w, panel_h},
						 0.05f, 8, (Color){40, 40, 50, 230});
	DrawRectangleRoundedLinesEx((Rectangle){px, py, panel_w, panel_h},
								0.05f, 8, 2, GOLD);

	DrawText("INVENTAIRE",
			 px + panel_w / 2 - MeasureText("INVENTAIRE", title_size) / 2,
			 py + 10, title_size, GOLD);
	DrawText(TextFormat("Objets: %d/%d", inv->nb_items, inv->capacity),
			 px + 15, py + 10 + title_size + 6, sub_size, LIGHTGRAY);

	DrawSlotGrid(inv, px + padding, py + 10 + title_size + sub_size + 14,
				 slot_size, padding, cols, font_size);

	DrawText("Fermer avec la touche assignée",
			 px + panel_w - 260, py + panel_h - 22,
			 sub_size - 2, GRAY);
}

void UnloadInventoryUI(Inventory *inv)
{
	if (inv->slot_texture.id > 0)
		UnloadTexture(inv->slot_texture);
}
