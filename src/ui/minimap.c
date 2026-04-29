#include "../../includes/dlf.h"

void InitMinimap(t_minimap *mm, int screen_w, int screen_h)
{
	mm->active = true;
	if (FileExists("assets/images/loc.png"))
		mm->loc_tex = LoadTexture("assets/images/loc.png");
	else
		mm->loc_tex = (Texture2D){0};
	mm->loc_x = screen_w - 100 - (mm->loc_tex.width * 0.1f);
	mm->loc_y = screen_h - 50 - (mm->loc_tex.height * 0.1f);
	mm->loc_color = WHITE;
}

void	UpdateMinimap(t_minimap *mm, float player_x,
		int screen_w, int screen_h, Settings *settings)
{
	float half_w;
	float map_width;
	float ratio;

	if (IsKeyPressed(settings->key_minimap))
		mm->active = !mm->active;
	if (!mm->active)
		return;

	map_width = screen_w - 200;
	half_w = (float)screen_w / 2.0f;
	ratio = player_x / (float)screen_w;
	mm->loc_x = 100 + ratio * map_width;
	mm->loc_y = screen_h - 50 - (mm->loc_tex.height * 0.1f);
	if (mm->loc_x > half_w)
		mm->loc_color.a = (unsigned char)(255 - (mm->loc_x - half_w));
	else
		mm->loc_color.a = (unsigned char)(255 - (half_w - mm->loc_x));
	if (mm->loc_color.a < 60)
		mm->loc_color.a = 60;
	(void)screen_h;
}

void DrawMinimap(t_minimap *mm, int screen_w, int screen_h)
{
	int bar_y;

	if (!mm->active)
		return;
	bar_y = screen_h * 0.95;
	DrawRectangle(90, bar_y - 15, screen_w - 180, 30,
				  (Color){0, 0, 0, 100});
	DrawRectangleLinesEx((Rectangle){90, bar_y - 15,
									 screen_w - 180, 30},
						 1, (Color){100, 100, 100, 150});
	DrawLine(screen_w / 2, bar_y - 25,
			 screen_w / 2, screen_h - 25, GREEN);
	DrawLine(100, bar_y, screen_w - 100, bar_y, RED);
	if (mm->loc_tex.id > 0)
		DrawTextureEx(mm->loc_tex, (Vector2){mm->loc_x, mm->loc_y},
					  0, 0.1f, mm->loc_color);
	else
		DrawCircle(mm->loc_x, mm->loc_y, 5, mm->loc_color);
	DrawText("[Carte]", screen_w - 170, screen_h - 70, 12, GRAY);
}

void UnloadMinimap(t_minimap *mm)
{
	if (mm->loc_tex.id > 0)
		UnloadTexture(mm->loc_tex);
}
