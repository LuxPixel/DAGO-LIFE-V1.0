#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include "dlf.h"

typedef struct
{
	t_time time;
	t_sun sun;
	Player player;
	t_weather weather;
	t_inventory inventory;
	t_minimap minimap;
	t_mission_list missions;
	t_shop_panel shop;

	Settings *settings;
	t_data *data;

	Texture2D road;
} GameScreen;

void InitGameScreen(GameScreen *gs, Settings *settings, t_data *data,
					int screen_width, int screen_height);
void UpdateGameScreen(GameScreen *gs, t_res *res, float dt,
					  int screen_width, int screen_height);
void DrawGameScreen(const GameScreen *gs, const t_res *res,
					int screen_width, int screen_height);
void UnloadGameScreen(GameScreen *gs);

#endif