#include "../../includes/settings_menu.h"

void InitSettingsMenu(t_settings_menu *menu)
{
	menu->theme.font = GetFontDefault();
	menu->theme.bg = (Color){20, 20, 30, 255};
	menu->theme.panel = (Color){40, 40, 60, 230};
	menu->theme.button = (Color){200, 0, 0, 255};		  // rouge
	menu->theme.button_hover = (Color){255, 60, 60, 255}; // rouge clair
	menu->theme.text = RAYWHITE;
	menu->theme.accent = (Color){0, 200, 100, 255}; // vert
	menu->theme.shadow = (Color){0, 0, 0, 80};
	menu->is_redefining_left = false;
	menu->is_redefining_right = false;
	menu->exit_requested = false;
}

void UpdateSettingsMenu(t_settings_menu *menu, t_settings *settings)
{
	int width = GetScreenWidth();
	int height = GetScreenHeight();
	Vector2 mouse_pos = GetMousePosition();

	// Définition des rectangles (ils peuvent aussi être passés ou recalculés)
	float panel_x = (float)width * 0.12f;
	float panel_y = (float)height * 0.10f;
	float panel_w = (float)width * 0.76f;
	float panel_h = (float)height * 0.78f;

	// Résolution : boutons gauche / droite
	Rectangle left_arrow = {panel_x + 220, panel_y + 84, 40, 34};
	Rectangle resolution_rec = {panel_x + 270, panel_y + 84, 260, 34};
	Rectangle right_arrow = {resolution_rec.x + resolution_rec.width + 10, resolution_rec.y, 40, 34};

	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
	{
		if (CheckCollisionPointRec(mouse_pos, left_arrow))
			settings->resolution_id = (settings->resolution_id + 2) % 3;
		if (CheckCollisionPointRec(mouse_pos, right_arrow))
			settings->resolution_id = (settings->resolution_id + 1) % 3;
	}

	// Sélecteur plein écran / fenêtré
	Rectangle fullscreen_btn = {panel_x + 220, panel_y + 150, 22, 22};
	Rectangle windowed_btn = {panel_x + 405, panel_y + 150, 22, 22};
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
	{
		if (CheckCollisionPointRec(mouse_pos, fullscreen_btn))
			settings->is_fullscreen = true;
		if (CheckCollisionPointRec(mouse_pos, windowed_btn))
			settings->is_fullscreen = false;
	}

	// Volume (glissière)
	float volume_bar_width = panel_w * 0.45f;
	Rectangle bar_volume = {panel_x + 220, panel_y + 220, volume_bar_width, 20};
	if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, bar_volume))
	{
		float t = (mouse_pos.x - bar_volume.x) / bar_volume.width;
		if (t < 0)
			t = 0;
		if (t > 1)
			t = 1;
		settings->volume = t;
	}

	// Redéfinition des touches
	Rectangle left_touch_rec = {panel_x + 260, panel_y + 286, 200, 34};
	Rectangle right_touch_rec = {panel_x + 260, panel_y + 336, 200, 34};
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, left_touch_rec))
		menu->is_redefining_left = true;
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, right_touch_rec))
		menu->is_redefining_right = true;

	if (menu->is_redefining_left)
	{
		int k = GetKeyPressed();
		if (k != 0)
		{
			settings->left_touch = k;
			menu->is_redefining_left = false;
		}
	}
	if (menu->is_redefining_right)
	{
		int k = GetKeyPressed();
		if (k != 0)
		{
			settings->right_touch = k;
			menu->is_redefining_right = false;
		}
	}

	// Boutons Appliquer / Quitter
	Rectangle apply_button = {panel_x + panel_w - 320, panel_y + panel_h - 80, 140, 50};
	Rectangle quit_button = {panel_x + panel_w - 160, panel_y + panel_h - 80, 140, 50};
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
	{
		if (CheckCollisionPointRec(mouse_pos, apply_button))
		{
			SaveSettings(settings);
			const t_resolution *res = &resolutions[settings->resolution_id];
			if (settings->is_fullscreen)
			{
				if (!IsWindowFullscreen())
					ToggleFullscreen();
			}
			else
			{
				SetWindowSize(res->width, res->height);

				if (IsWindowFullscreen())
				{
					ToggleFullscreen();
				}
			}
			SetMasterVolume(settings->volume);
		}
		else if (CheckCollisionPointRec(mouse_pos, quit_button))
		{
			menu->exit_requested = true;
		}
	}
}

void DrawSettingsMenu(const t_settings_menu *menu, const t_settings *settings)
{
	int width = GetScreenWidth();
	int height = GetScreenHeight();
	Vector2 mouse_pos = GetMousePosition();

	float panel_x = (float)width * 0.12f;
	float panel_y = (float)height * 0.10f;
	float panel_w = (float)width * 0.76f;
	float panel_h = (float)height * 0.78f;

	Rectangle panel = {panel_x, panel_y, panel_w, panel_h};
	DrawRectangleRounded(panel, 0.02f, 4, Fade(menu->theme.panel, 0.95f));
	DrawTextEx(menu->theme.font, "PARAMETRES", (Vector2){panel_x + 20, panel_y + 20}, 40, 1, menu->theme.text);

	// Résolution
	DrawTextEx(menu->theme.font, "Resolution :", (Vector2){panel_x + 40, panel_y + 90}, 22, 1, menu->theme.text);

	Rectangle left_arrow = {panel_x + 220, panel_y + 84, 40, 34};
	Rectangle resolution_rec = {panel_x + 270, panel_y + 84, 260, 34};
	Rectangle right_arrow = {resolution_rec.x + resolution_rec.width + 10, resolution_rec.y, 40, 34};

	bool left_survol = CheckCollisionPointRec(mouse_pos, left_arrow);
	bool right_survol = CheckCollisionPointRec(mouse_pos, right_arrow);

	DrawButton(left_arrow, "<", left_survol, menu->theme);
	DrawRectangleRounded(resolution_rec, 0.08f, 4, Fade((Color){0, 0, 0, 120}, 0.3f));
	const char *res_name = resolutions[settings->resolution_id].name;
	float text_width = MeasureTextEx(menu->theme.font, res_name, 22, 1).x;
	DrawTextEx(menu->theme.font, res_name,
			   (Vector2){resolution_rec.x + resolution_rec.width / 2 - text_width / 2, resolution_rec.y + 4},
			   22, 1, settings->is_fullscreen ? GRAY : menu->theme.text);
	DrawButton(right_arrow, ">", right_survol, menu->theme);

	// Mode plein écran / fenêtré
	DrawTextEx(menu->theme.font, "MODE :", (Vector2){panel_x + 40, panel_y + 150}, 22, 1, menu->theme.text);
	DrawRectangle(panel_x + 220, panel_y + 150, 22, 22, WHITE);
	DrawTextEx(menu->theme.font, "FULLSCREEN", (Vector2){panel_x + 250, panel_y + 150}, 22, 1, WHITE);
	DrawRectangle(panel_x + 405, panel_y + 150, 22, 22, WHITE);
	DrawTextEx(menu->theme.font, "WINDOWED", (Vector2){panel_x + 435, panel_y + 150}, 22, 1, WHITE);
	if (settings->is_fullscreen)
		DrawRectangle(panel_x + 224, panel_y + 154, 14, 14, GRAY);
	else
		DrawRectangle(panel_x + 409, panel_y + 154, 14, 14, GRAY);

	// Volume
	DrawTextEx(menu->theme.font, TextFormat("Volume : %d%%", (int)(settings->volume * 100)),
			   (Vector2){panel_x + 40, panel_y + 220}, 22, 1, menu->theme.text);
	Rectangle bar_volume = {panel_x + 220, panel_y + 220, panel_w * 0.45f, 20};
	DrawCursor(bar_volume, settings->volume, menu->theme);

	// Touche gauche
	DrawTextEx(menu->theme.font, "Touche 'Gauche' :", (Vector2){panel_x + 40, panel_y + 290}, 22, 1, menu->theme.text);
	Rectangle left_touch_rec = {panel_x + 260, panel_y + 286, 200, 34};
	DrawRectangleRounded(left_touch_rec, 0.08f, 4, Fade(menu->theme.button, menu->is_redefining_left ? 1.0f : 0.6f));
	DrawTextEx(menu->theme.font, CheckKeyName(settings->left_touch),
			   (Vector2){left_touch_rec.x + 10, left_touch_rec.y + 4}, 22, 1, menu->theme.text);
	if (menu->is_redefining_left)
		DrawTextEx(menu->theme.font, "Appuyez sur une touche...",
				   (Vector2){left_touch_rec.x + left_touch_rec.width + 5, left_touch_rec.y + 4}, 20, 1, menu->theme.text);

	// Touche droite
	DrawTextEx(menu->theme.font, "Touche 'Droite' :", (Vector2){panel_x + 40, panel_y + 340}, 22, 1, menu->theme.text);
	Rectangle right_touch_rec = {panel_x + 260, panel_y + 336, 200, 34};
	DrawRectangleRounded(right_touch_rec, 0.08f, 4, Fade(menu->theme.button, menu->is_redefining_right ? 1.0f : 0.6f));
	DrawTextEx(menu->theme.font, CheckKeyName(settings->right_touch),
			   (Vector2){right_touch_rec.x + 10, right_touch_rec.y + 4}, 22, 1, menu->theme.text);
	if (menu->is_redefining_right)
		DrawTextEx(menu->theme.font, "Appuyez sur une touche...",
				   (Vector2){right_touch_rec.x + right_touch_rec.width + 5, right_touch_rec.y + 4}, 20, 1, menu->theme.text);

	// Boutons Appliquer / Quitter
	Rectangle apply_button = {panel_x + panel_w - 320, panel_y + panel_h - 80, 140, 50};
	Rectangle quit_button = {panel_x + panel_w - 160, panel_y + panel_h - 80, 140, 50};
	bool survol_apply = CheckCollisionPointRec(mouse_pos, apply_button);
	bool survol_quit = CheckCollisionPointRec(mouse_pos, quit_button);
	DrawButton(apply_button, "APPLIQUER", survol_apply, menu->theme);
	DrawButton(quit_button, "QUITTER", survol_quit, menu->theme);

	// Pied de page
	DrawTextEx(menu->theme.font, "Dago Life - Parametres",
			   (Vector2){panel_x + 20, panel_y + panel_h - 40}, 18, 1, Fade(menu->theme.text, 0.8f));
}

void CloseSettingsMenu(t_settings_menu *menu)
{
	(void)menu;
}