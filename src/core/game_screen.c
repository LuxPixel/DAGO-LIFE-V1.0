#include "../../includes/dlf.h"

static void DrawRoad(Texture2D road, int screen_width, int screen_height)
{
    int roadHeight = screen_height * 0.36f;
    
    // Calculer combien de textures entières tiennent à l'écran + 1
    int texturesNeeded = (screen_width / road.width) + 2;  // +2 pour sécurité
    
    for (int i = 0; i < texturesNeeded; i++)
    {
        Rectangle dst = {i * road.width, screen_height - roadHeight, road.width, roadHeight};
        DrawTexturePro(road, (Rectangle){0, 0, road.width, road.height}, 
                       dst, (Vector2){0, 0}, 0, WHITE);
    }
}

void InitGameScreen(GameScreen *gs, Settings *settings, t_data *data,
					int screen_width, int screen_height)
{
	/* Pointeurs externes */
	gs->settings = settings;
	gs->data = data;

	/* Cycle jour/nuit et soleil */
	InitTimeCycle(&gs->time, &gs->sun, screen_width, screen_height);

	/* Joueur – dépend des settings pour les touches */
	InitPlayer(&gs->player, screen_width, screen_height);

	/* Météo */
	InitWeather(&gs->weather);

	/* Inventaire */
	InitInventory(&gs->inventory, 10);
	InitInventoryUI(&gs->inventory); /* La fonction n'accepte qu'un seul argument */

	/* Mini‑carte */
	InitMinimap(&gs->minimap, screen_width, screen_height);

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

void UpdateGameScreen(GameScreen *gs, t_res *res, float dt,
					  int screen_width, int screen_height)
{
	/* Soleil et temps */
	UpdateTime(&gs->time, dt);
	UpdateSun(&gs->sun, gs->time, screen_width, screen_height); /* Passage par valeur, pas par pointeur */

	/* Joueur */
	UpdatePlayer(&gs->player, screen_width, *gs->settings);

	/* Modules additionnels */
	UpdateWeather(&gs->weather, dt);
	UpdateInventoryUI(&gs->inventory, gs->settings);
	UpdateMinimap(&gs->minimap, gs->player.position.x,
				  screen_width, screen_height, gs->settings);
	UpdateShopPanel(&gs->shop, gs->settings);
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

void DrawGameScreen(const GameScreen *gs, const t_res *res,
					int screen_width, int screen_height)
{
	DrawSky(gs->time);
	DrawSun(gs->sun);
	BeginMode2D(res->camera);
	/* Fond du décor */
	DrawRoad(gs->road, screen_width, screen_height);
	DrawPlayer(gs->player);	
	EndMode2D();

	/* Effets météo */
	DrawWeather((t_weather *)&gs->weather); /* Cast pour enlever le const */
	
	/* HUD – Vola / heure */
	DrawRectangleRounded((Rectangle){20, 10, 200, 20}, 0.8f, 8, DARKGRAY);
	DrawRectangleRounded((Rectangle){20, 10, 100, 20}, 0.8f, 8, GREEN);
	DrawText(TextFormat("Vola : %d Ar", gs->data->money), 20, 40, 20, YELLOW);
	DrawTime(gs->time);

	/* Modules UI */
	DrawMinimap((t_minimap *)&gs->minimap, screen_width, screen_height); /* Cast pour enlever le const */
	DrawInventoryUI((t_inventory *)&gs->inventory);						 /* Cast pour enlever le const */
	DrawMissionStatus((t_mission_list *)&gs->missions, gs->settings);	 /* Cast pour enlever le const */
	DrawShopPanel((t_shop_panel *)&gs->shop);							 /* Cast pour enlever le const */

	/* Raccourcis clavier affichés en bas */
	DrawText(TextFormat("[%s] Inventaire  [%s] Missions  [%s] Minimap  [%s] Boutique  [%s] Quitter",
						CheckKeyName(gs->settings->key_inventory),
						CheckKeyName(gs->settings->key_mission),
						CheckKeyName(gs->settings->key_minimap),
						CheckKeyName(gs->settings->key_shop),
						CheckKeyName(gs->settings->key_quit)),
			 10, screen_height - 18, 12, (Color){200, 200, 200, 150});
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