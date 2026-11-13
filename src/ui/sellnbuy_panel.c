#include "../../includes/dlf.h"

static PanelButton *NewPanelBtn(char *word, Rectangle rect,
								Color color, PanelState state)
{
	PanelButton *btn = malloc(sizeof(PanelButton));
	if (!btn) return NULL;
	btn->word = word;
	btn->rectangle = rect;
	btn->color = color;
	btn->state = state;
	btn->next = NULL;
	return btn;
}

void InitShopPanel(ShopPanel *sp)
{
	int sw = GetScreenWidth();
	int sh = GetScreenHeight();

	// --- Fullscreen only : panneau proportionnel ---
	int panel_w = (int)(sw * 0.40f);
	if (panel_w < 400) panel_w = 400;
	if (panel_w > 900) panel_w = 900;

	int panel_h = (int)(sh * 0.60f);
	if (panel_h < 400) panel_h = 400;
	if (panel_h > 900) panel_h = 900;

	int btn_w = (int)(panel_w * 0.55f);
	int btn_h = (int)(panel_h * 0.14f);
	if (btn_h < 50) btn_h = 50;
	if (btn_h > 110) btn_h = 110;

	int spacing = (int)(btn_h * 0.18f);

	int panel_x = (sw - panel_w) / 2;
	int panel_y = (sh - panel_h) / 2;

	sp->active = false;
	sp->current_state = PANEL_CLOSED;
	sp->bg_rect = (Rectangle){(float)panel_x, (float)panel_y,
							   (float)panel_w, (float)panel_h};

	int bx = panel_x + (panel_w - btn_w) / 2;
	int by = panel_y + (int)(panel_h * 0.18f);

	sp->buttons = NewPanelBtn("Acheter",
							  (Rectangle){(float)bx, (float)by, (float)btn_w, (float)btn_h},
							  BLUE, PANEL_BUY);
	sp->buttons->next = NewPanelBtn("Vendre",
									(Rectangle){(float)bx, (float)(by + btn_h + spacing), (float)btn_w, (float)btn_h},
									BLUE, PANEL_SELL);
	sp->buttons->next->next = NewPanelBtn("Parler",
										  (Rectangle){(float)bx, (float)(by + 2 * (btn_h + spacing)), (float)btn_w, (float)btn_h},
										  BLUE, PANEL_TALK);
	sp->buttons->next->next->next = NewPanelBtn("Sortir",
												(Rectangle){(float)bx, (float)(by + 3 * (btn_h + spacing)), (float)btn_w, (float)btn_h},
												BLUE, PANEL_CLOSED);
}

PanelState UpdateShopPanel(ShopPanel *sp, Settings *settings)
{
	Vector2 mouse;
	PanelButton *curr;
	Color hover;

	if (IsKeyPressed(settings->key_shop))
		sp->active = !sp->active;
	if (!sp->active)
		return PANEL_CLOSED;

	mouse = GetMousePosition();
	hover = (Color){0, 50, 241, 255};
	curr = sp->buttons;
	while (curr)
	{
		if (CheckCollisionPointRec(mouse, curr->rectangle))
		{
			curr->color = hover;
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			{
				sp->current_state = curr->state;
				if (curr->state == PANEL_CLOSED)
					sp->active = false;
				return curr->state;
			}
		}
		else
			curr->color = BLUE;
		curr = curr->next;
	}
	return sp->current_state;
}

void DrawShopPanel(const ShopPanel *sp)
{
	const PanelButton *curr;

	if (!sp->active)
		return;

	DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
				  (Color){0, 0, 0, 120});
	DrawRectangleRounded(sp->bg_rect, 0.05f, 8, (Color){50, 50, 60, 230});
	DrawRectangleRoundedLinesEx(sp->bg_rect, 0.05f, 8, 2, GOLD);

	// Titre proportionnel
	int title_size = (int)(sp->bg_rect.height * 0.07f);
	if (title_size < 20) title_size = 20;
	if (title_size > 40) title_size = 40;
	DrawText("BOUTIQUE",
			 (int)(sp->bg_rect.x + sp->bg_rect.width / 2 - MeasureText("BOUTIQUE", title_size) / 2),
			 (int)(sp->bg_rect.y + 15), title_size, GOLD);

	// Boutons : police proportionnelle
	int font_size = (int)(sp->bg_rect.height * 0.05f);
	if (font_size < 16) font_size = 16;
	if (font_size > 32) font_size = 32;

	curr = sp->buttons;
	while (curr)
	{
		DrawRectangleRounded(curr->rectangle, 0.3f, 8, curr->color);
		DrawRectangleRoundedLinesEx(curr->rectangle, 0.3f, 8, 2,
									(Color){100, 100, 200, 255});
		int text_len = MeasureText(curr->word, font_size);
		int text_x = (int)(curr->rectangle.x + curr->rectangle.width / 2 - text_len / 2);
		int text_y = (int)(curr->rectangle.y + curr->rectangle.height / 2 - font_size / 2);
		DrawText(curr->word, text_x, text_y, font_size, WHITE);
		curr = curr->next;
	}

	int hint_size = font_size - 6;
	if (hint_size < 10) hint_size = 10;
	DrawText("[Boutique] Fermer",
			 (int)(sp->bg_rect.x + sp->bg_rect.width - 130),
			 (int)(sp->bg_rect.y + sp->bg_rect.height - 25),
			 hint_size, GRAY);
}

void FreeShopPanel(ShopPanel *sp)
{
	PanelButton *curr = sp->buttons;
	while (curr) {
		PanelButton *tmp = curr;
		curr = curr->next;
		free(tmp);
	}
	sp->buttons = NULL;
}
