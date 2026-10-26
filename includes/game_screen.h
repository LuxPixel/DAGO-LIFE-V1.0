#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include "dlf.h"
#include "dialogue.h"

typedef struct
{
	Settings *settings;
	Data *data;
	
	Camera2D camera;

	t_time time;
	t_sun sun;
	Player player;
	NPCManager npc_manager;
	Weather weather;
	Inventory inventory;
	Minimap minimap;
	MissionList missions;
	ShopPanel shop;
	Dialogue dialogue;
} GameScreen;

void InitGameScreen(GameScreen *gs, Settings *settings, Data *data,
					Screen screen);
void UpdateGameScreen(GameScreen *gs, Res *res, Screen screen, float dt);
void DrawGameScreen(const GameScreen *gs, const Res *res, Screen screen);
void UnloadGameScreen(GameScreen *gs);

#endif
