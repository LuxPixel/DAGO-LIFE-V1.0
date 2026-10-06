#ifndef SETTINGS_MENU_H
#define SETTINGS_MENU_H

#include "settings.h"
#include "raylib.h"

typedef struct
{
	Themes theme;
	bool is_redefining_left;
	bool is_redefining_right;
	bool exit_requested;
} Settings_menu;

void InitSettingsMenu(Settings_menu *menu);
void UpdateSettingsMenu(Settings_menu *menu, Settings *settings);
void DrawSettingsMenu(const Settings_menu *menu, const Settings *settings);
void CloseSettingsMenu(Settings_menu *menu);

#endif