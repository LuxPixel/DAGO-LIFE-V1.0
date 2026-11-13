#include "../../includes/dlf.h"

void InitMinimap(Minimap *mm, int screen_w, int screen_h)
{
	mm->active = true;
	if (FileExists("assets/images/loc.png"))
		mm->loc_tex = LoadTexture("assets/images/loc.png");
	else
		mm->loc_tex = (Texture2D){0};

	// Fullscreen only : marges proportionnelles
	float margin_r = screen_w * 0.06f;
	float margin_b = screen_h * 0.06f;
	if (margin_r < 60) margin_r = 60;
	if (margin_b < 40) margin_b = 40;

	mm->loc_x = screen_w - margin_r - (mm->loc_tex.width * 0.1f);
	mm->loc_y = screen_h - margin_b - (mm->loc_tex.height * 0.1f);
	mm->loc_color = WHITE;
}

void UpdateMinimap(Minimap *mm, float player_x,
				   int screen_w, int screen_h, Settings *settings)
{
	float half_w, map_width, ratio;

	if (IsKeyPressed(settings->key_minimap))
		mm->active = !mm->active;
	if (!mm->active)
		return;

	// Fullscreen only : barre proportionnelle
	float margin = screen_w * 0.09f;
	if (margin < 90) margin = 90;
	if (margin > 260) margin = 260;

	map_width = screen_w - margin * 2;
	half_w = (float)screen_w / 2.0f;
	ratio = player_x / MAP_WIDTH;
	mm->loc_x = margin + ratio * map_width;
	mm->loc_y = screen_h - (screen_h * 0.06f) - (mm->loc_tex.height * 0.1f);
	if (mm->loc_y < 0) mm->loc_y = screen_h * 0.94f;

	if (mm->loc_x > half_w)
		mm->loc_color.a = (unsigned char)(255 - (mm->loc_x - half_w));
	else
		mm->loc_color.a = (unsigned char)(255 - (half_w - mm->loc_x));
	if (mm->loc_color.a < 60)
		mm->loc_color.a = 60;
}

void DrawMinimap(const Minimap *mm, int screen_w, int screen_h)
{
	if (!mm->active)
		return;

	// Fullscreen only : barre centrée, proportionnelle
	float margin = screen_w * 0.09f;
	if (margin < 90)  margin = 90;
	if (margin > 260) margin = 260;

	int bar_y = (int)(screen_h * 0.95f);
	int bar_w = (int)(screen_w - margin * 2);
	int bar_x = (int)margin;

	DrawRectangle(bar_x, bar_y - 15, bar_w, 30, (Color){0, 0, 0, 100});
	DrawRectangleLinesEx((Rectangle){(float)bar_x, (float)(bar_y - 15),
									 (float)bar_w, 30.0f},
						 1, (Color){100, 100, 100, 150});
	DrawLine(screen_w / 2, bar_y - 25, screen_w / 2, screen_h - 25, GREEN);
	DrawLine(bar_x, bar_y, bar_x + bar_w, bar_y, RED);

	if (mm->loc_tex.id > 0)
		DrawTextureEx(mm->loc_tex, (Vector2){mm->loc_x, mm->loc_y},
					  0, 0.1f, mm->loc_color);
	else
		DrawCircle((int)mm->loc_x, (int)mm->loc_y, 5, mm->loc_color);

	DrawText("[Carte]", screen_w - (int)margin - 70,
			 screen_h - 70, 12, GRAY);
}

void UnloadMinimap(Minimap *mm)
{
	if (mm->loc_tex.id > 0)
		UnloadTexture(mm->loc_tex);
}
