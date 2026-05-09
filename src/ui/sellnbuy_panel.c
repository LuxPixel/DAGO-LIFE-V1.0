#include "../../includes/dlf.h"

static t_panel_btn *NewPanelBtn(char *word, Rectangle rect,
								Color color, t_panel_state state)
{
	t_panel_btn *btn;

	btn = malloc(sizeof(t_panel_btn));
	if (!btn)
		return (NULL);
	btn->word = word;
	btn->rectangle = rect;
	btn->color = color;
	btn->state = state;
	btn->next = NULL;
	return (btn);
}

void InitShopPanel(t_shop_panel *sp)
{
	int sw;
	int sh;
	int bx;
	int by;

	sw = GetScreenWidth();
	sh = GetScreenHeight();
	sp->active = false;
	sp->current_state = PANEL_CLOSED;
	sp->bg_rect = (Rectangle){sw / 2 - 300, sh / 2 - 225, 600, 450};
	bx = sw / 2 - 100;
	by = sh / 2 - 160;
	sp->buttons = NewPanelBtn("Acheter", (Rectangle){bx, by, 200, 80},
							  BLUE, PANEL_BUY);
	sp->buttons->next = NewPanelBtn("Vendre",
									(Rectangle){bx, by + 100, 200, 80}, BLUE, PANEL_SELL);
	sp->buttons->next->next = NewPanelBtn("Parler",
										  (Rectangle){bx, by + 200, 200, 80}, BLUE, PANEL_TALK);
	sp->buttons->next->next->next = NewPanelBtn("Sortir",
												(Rectangle){bx, by + 300, 200, 80}, BLUE, PANEL_CLOSED);
}

t_panel_state	UpdateShopPanel(t_shop_panel *sp, Settings *settings)
{
	Vector2 mouse;
	t_panel_btn *curr;
	Color hover;

	if (IsKeyPressed(settings->key_shop))
		sp->active = !sp->active;
	if (!sp->active)
		return (PANEL_CLOSED);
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
				return (curr->state);
			}
		}
		else
			curr->color = BLUE;
		curr = curr->next;
	}
	return (sp->current_state);
}

void DrawShopPanel(t_shop_panel *sp)
{
	t_panel_btn *curr;
	int text_len;
	int text_x;
	int text_y;
	int font_size;

	if (!sp->active)
		return;
	DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
				  (Color){0, 0, 0, 120});
	DrawRectangleRounded(sp->bg_rect, 0.05f, 8,
						 (Color){50, 50, 60, 230});
	DrawRectangleRoundedLinesEx(sp->bg_rect, 0.05f, 8, 2, GOLD);
	DrawText("BOUTIQUE", sp->bg_rect.x + sp->bg_rect.width / 2 - MeasureText("BOUTIQUE", 28) / 2,
			 sp->bg_rect.y + 15, 28, GOLD);
	font_size = 24;
	curr = sp->buttons;
	while (curr)
	{
		DrawRectangleRounded(curr->rectangle, 0.3f, 8, curr->color);
		DrawRectangleRoundedLinesEx(curr->rectangle, 0.3f, 8, 2,
									(Color){100, 100, 200, 255});
		text_len = MeasureText(curr->word, font_size);
		text_x = curr->rectangle.x + (curr->rectangle.width / 2) - (text_len / 2);
		text_y = curr->rectangle.y + (curr->rectangle.height / 2) - (font_size / 2);
		DrawText(curr->word, text_x, text_y, font_size, WHITE);
		curr = curr->next;
	}
	DrawText("[Boutique] Fermer", sp->bg_rect.x + sp->bg_rect.width - 130,
		sp->bg_rect.y + sp->bg_rect.height - 25, 12, GRAY);
}

void FreeShopPanel(t_shop_panel *sp)
{
	t_panel_btn *curr;
	t_panel_btn *tmp;

	curr = sp->buttons;
	while (curr)
	{
		tmp = curr;
		curr = curr->next;
		free(tmp);
	}
	sp->buttons = NULL;
}
