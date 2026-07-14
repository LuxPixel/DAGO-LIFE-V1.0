#include "../../includes/dlf.h"

void InitGameScreen(GameScreen *gs, Settings *settings, Data *data,
					Screen screen)
{
	gs->settings = settings;
	gs->data = data;
	//	InitTimeCycle(&gs->time, &gs->sun, screen.width, screen.height);
	gs->camera = (Camera2D){0};
	gs->camera.target = (Vector2){screen.width / 2, screen.height * 0.8};
	gs->camera.offset = (Vector2){screen.width / 2, screen.height / 2};
	InitPlayer(&gs->player, screen);
	//	InitWeather(&gs->weather);
	//	InitInventory(&gs->inventory, 10);
	//	InitInventoryUI(&gs->inventory);
	//	InitMinimap(&gs->minimap, screen.width, screen.height);
	// InitMissions(&gs->missions);
	// InitShopPanel(&gs->shop);
	// AddInvItem(&gs->inventory, NewInvItem(1, "Vary", 500, 2));
	// AddInvItem(&gs->inventory, NewInvItem(2, "Hena", 700, 1));
	// AddInvItem(&gs->inventory, NewInvItem(4, "Legume", 400, 1));
	// gs->road = LoadTextureFromFile("assets/images/road_00.png");
}

void UpdateGameScreen(GameScreen *gs, Res *res, Screen screen, float dt)
{
	(void)screen;
	// UpdateTime(&gs->time, res->dt);
	// UpdateSun(&gs->sun, gs->time, screen.width, screen.height);

	UpdatePlayer(&gs->player, *gs->settings, dt);

	// UpdateWeather(&gs->weather, res->dt);
	// UpdateInventoryUI(&gs->inventory, gs->settings);
	// UpdateMinimap(&gs->minimap, gs->player.position.x,
	// 			  screen.width, screen.height, gs->settings);
	// UpdateMissionStatus(&gs->missions, gs->settings);
	// PanelState state = UpdateShopPanel(&gs->shop, gs->settings);
	// if (state == PANEL_BUY) {
	// 	// Ouvrir un sous‑menu d’achat (à implémenter)
	// } else if (state == PANEL_SELL) {
	// 	// Ouvrir un sous‑menu de vente
	// }
	// CheckMissionProgress(&gs->missions, &gs->inventory, &gs->data->money);

	// if (IsKeyPressed(KEY_F1))
	// 	gs->weather.fog_active = !gs->weather.fog_active;
	// if (IsKeyPressed(KEY_F2))
	// 	gs->weather.rain_active = !gs->weather.rain_active;
	// if (IsKeyPressed(KEY_F3))
	// 	gs->weather.thunder_active = !gs->weather.thunder_active;
	// if (IsKeyPressed(KEY_F4))
	// 	gs->weather.smoke_active = !gs->weather.smoke_active;

	if (IsKeyPressed(gs->settings->key_quit))
		res->current_state = GAME_OVER_MENU;
}

void DrawGameScreen(const GameScreen *gs, const Res *res, Screen screen)
{
	(void)res;
	// DrawSky(gs->time);
	// DrawSun(gs->sun);
	DrawRectangle(0, 0, screen.width, screen.height, SKYBLUE);
	
	
	DrawRectangle(0, screen.height*0.8, screen.width, screen.height*0.3, DARKGRAY);

	for (int i = -1; i < MAP_WIDTH; i++) {
		DrawRectangle(i*100, (screen.height*0.9)-5, 50, 10, WHITE);
	}
	
	DrawPlayer(gs->player);	

	// DrawWeather((Weather *)&gs->weather);
	
	// DrawRectangleRounded((Rectangle){20, 10, 200, 20}, 0.8f, 8, DARKGRAY);
	// DrawRectangleRounded((Rectangle){20, 10, 100, 20}, 0.8f, 8, GREEN);
	// DrawText(TextFormat("Vola : %d Ar", gs->data->money), 20, 40, 20, YELLOW);
	// DrawTime(gs->time);

	// DrawMinimap(&gs->minimap, screen.width, screen.height);
	// DrawInventoryUI(&gs->inventory);
	// DrawMissionStatus(&gs->missions);
	// DrawShopPanel(&gs->shop);

	// DrawText(TextFormat("[%s] Inventaire  [%s] Missions  [%s] Minimap  [%s] Boutique  [%s] Quitter",
	// 					CheckKeyName(gs->settings->key_inventory),
	// 					CheckKeyName(gs->settings->key_mission),
	// 					CheckKeyName(gs->settings->key_minimap),
	// 					CheckKeyName(gs->settings->key_shop),
	// 					CheckKeyName(gs->settings->key_quit)),
	// 		 10, screen.height - 18, 12, (Color){200, 200, 200, 150});
}

void UnloadGameScreen(GameScreen *gs)
{
	// FreeShopPanel(&gs->shop);
	// FreeInventory(&gs->inventory);
	// UnloadInventoryUI(&gs->inventory);
	// UnloadMinimap(&gs->minimap);
	// UnloadWeather(&gs->weather);
	// UnloadTexture(gs->road);
	gs->settings = NULL;
	gs->data = NULL;
}
