#ifndef SETTINGS_MENU_H
#define SETTINGS_MENU_H

#include "settings.h"
#include "raylib.h"

typedef struct
{
	t_themes theme;
	bool is_redefining_left;
	bool is_redefining_right;
	bool exit_requested;
} t_settings_menu;

void InitSettingsMenu(t_settings_menu *menu);
void UpdateSettingsMenu(t_settings_menu *menu, t_settings *settings);
void DrawSettingsMenu(const t_settings_menu *menu, const t_settings *settings);
void CloseSettingsMenu(t_settings_menu *menu);

#endif