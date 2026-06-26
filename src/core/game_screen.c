#include "../../includes/dlf.h"

/* Draw a long tiled road around the player camera target. */
static void DrawRoad(Texture2D road, Screen screen, float player_x)
{
	float road_height;
	float ground_y;
	int start_x;
	int i;

	road_height = screen.height * 0.3f;
	ground_y = screen.height * 0.75f;
	start_x = ((int)player_x / road.width) - 5;
	i = 0;
	while (i < 15)
	{
		float pos_x;
		Rectangle dst;

		pos_x = (start_x + i) * road.width;
		dst = (Rectangle){pos_x, ground_y - road_height,
						  road.width, road_height};
		DrawTexturePro(road, (Rectangle){0, 0, road.width, road.height},
					   dst, (Vector2){0, 0}, 0, WHITE);
		i++;
	}
}

void InitGameScreen(GameScreen *gs, Settings *settings, Data *data,
					Screen screen)
{
	/* Pointeurs externes */
	gs->settings = settings;
	gs->data = data;

	/* Cycle jour/nuit et soleil */
	InitTimeCycle(&gs->time, &gs->sun, screen.width, screen.height);

	/* Joueur – dépend des settings pour les touches */
	InitPlayer(&gs->player, screen.width, screen.height);

	/* Météo */
	InitWeather(&gs->weather);

	/* Inventaire */
	InitInventory(&gs->inventory, 10);
	InitInventoryUI(&gs->inventory); /* La fonction n'accepte qu'un seul argument */

	/* Mini‑carte */
	InitMinimap(&gs->minimap, screen.width, screen.height);

	/* Missions */
	InitMissions(&gs->missions);

	/* Boutique */
	InitShopPanel(&gs->shop);

	/* Objets de départ (comme dans main.c) */
	AddInvItem(&gs->inventory, NewInvItem(1, "Vary", 500, 2));
	AddInvItem(&gs->inventory, NewInvItem(2, "Hena", 700, 1));
	AddInvItem(&gs->inventory, NewInvItem(4, "Legume", 400, 1));

	gs->road = LoadTextureFromFile("assets/images/road_00.png");
}

void UpdateGameScreen(GameScreen *gs, Res *res, Screen screen)
{
	/* Soleil et temps */
	UpdateTime(&gs->time, res->dt);
	UpdateSun(&gs->sun, gs->time, screen.width, screen.height); /* Passage par valeur, pas par pointeur */

	/* Joueur */
	UpdatePlayer(&gs->player, screen.width, *gs->settings);

	/* Modules additionnels */
	UpdateWeather(&gs->weather, res->dt);
	UpdateInventoryUI(&gs->inventory, gs->settings);
	UpdateMinimap(&gs->minimap, gs->player.position.x,
				  screen.width, screen.height, gs->settings);
	UpdateMissionStatus(&gs->missions, gs->settings);
	PanelState state = UpdateShopPanel(&gs->shop, gs->settings);
	if (state == PANEL_BUY) {
		// Ouvrir un sous‑menu d’achat (à implémenter)
	} else if (state == PANEL_SELL) {
		// Ouvrir un sous‑menu de vente
	}
	CheckMissionProgress(&gs->missions, &gs->inventory, &gs->data->money);

	/* Touches météo F1‑F4 */
	if (IsKeyPressed(KEY_F1))
		gs->weather.fog_active = !gs->weather.fog_active;
	if (IsKeyPressed(KEY_F2))
		gs->weather.rain_active = !gs->weather.rain_active;
	if (IsKeyPressed(KEY_F3))
		gs->weather.thunder_active = !gs->weather.thunder_active;
	if (IsKeyPressed(KEY_F4))
		gs->weather.smoke_active = !gs->weather.smoke_active;

	/* Quitter vers le menu de fin */
	if (IsKeyPressed(gs->settings->key_quit))
		res->current_state = GAME_OVER_MENU;
}

void DrawGameScreen(const GameScreen *gs, const Res *res, Screen screen)
{
	DrawSky(gs->time);
	DrawSun(gs->sun);
	BeginMode2D(res->camera);
	/* Fond du décor */
	DrawRoad(gs->road, screen, gs->player.position.x);
	DrawPlayer(gs->player);	
	EndMode2D();

	/* Effets météo */
	DrawWeather((Weather *)&gs->weather); /* Cast pour enlever le const */
	
	/* HUD – Vola / heure */
	DrawRectangleRounded((Rectangle){20, 10, 200, 20}, 0.8f, 8, DARKGRAY);
	DrawRectangleRounded((Rectangle){20, 10, 100, 20}, 0.8f, 8, GREEN);
	DrawText(TextFormat("Vola : %d Ar", gs->data->money), 20, 40, 20, YELLOW);
	DrawTime(gs->time);

	/* Modules UI */
	DrawMinimap(&gs->minimap, screen.width, screen.height);
	DrawInventoryUI(&gs->inventory);
	DrawMissionStatus(&gs->missions);
	DrawShopPanel(&gs->shop);

	/* Raccourcis clavier affichés en bas */
	DrawText(TextFormat("[%s] Inventaire  [%s] Missions  [%s] Minimap  [%s] Boutique  [%s] Quitter",
						CheckKeyName(gs->settings->key_inventory),
						CheckKeyName(gs->settings->key_mission),
						CheckKeyName(gs->settings->key_minimap),
						CheckKeyName(gs->settings->key_shop),
						CheckKeyName(gs->settings->key_quit)),
			 10, screen.height - 18, 12, (Color){200, 200, 200, 150});
}

void UnloadGameScreen(GameScreen *gs)
{
	FreeShopPanel(&gs->shop);
	FreeInventory(&gs->inventory);
	UnloadInventoryUI(&gs->inventory);
	UnloadMinimap(&gs->minimap);
	UnloadWeather(&gs->weather);
	UnloadTexture(gs->road);
	/* Les pointeurs settings/data appartiennent à main, on ne les libère pas */
	gs->settings = NULL;
	gs->data = NULL;
}
