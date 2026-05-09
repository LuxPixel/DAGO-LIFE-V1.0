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

void InitGameScreen(GameScreen *gs, Settings *settings, t_data *data);
void UpdateGameScreen(GameScreen *gs, t_res *res, float dt);
void DrawGameScreen(const GameScreen *gs, const t_res *res);
void UnloadGameScreen(GameScreen *gs);

#endif