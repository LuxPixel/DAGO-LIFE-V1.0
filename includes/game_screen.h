#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include "dlf.h"

typedef struct
{
	t_time time;
	t_sun sun;
	Player player;
	Weather weather;
	Inventory inventory;
	Minimap minimap;
	MissionList missions;
	ShopPanel shop;

	Settings *settings;
	Data *data;

	Texture2D road;
} GameScreen;

void InitGameScreen(GameScreen *gs, Settings *settings, Data *data,
					int screen_width, int screen_height);
void UpdateGameScreen(GameScreen *gs, Res *res, float dt,
					  int screen_width, int screen_height);
void DrawGameScreen(const GameScreen *gs, const Res *res,
					int screen_width, int screen_height);
void UnloadGameScreen(GameScreen *gs);

#endif