#include "../../includes/dlf.h"

void InitGameScreen(GameScreen *gs, Settings *settings, Data *data,
					Screen screen)
{
	gs->settings = settings;
	gs->data = data;
	InitTime(&gs->time, &gs->sun, screen);
	InitPlayer(&gs->player, screen);
	InitNPCManager(&gs->npc_manager);
	InitCamera2D(&gs->camera, gs->player, screen);
	InitWeather(&gs->weather);
	InitInventory(&gs->inventory, 10);
	InitInventoryUI(&gs->inventory);
	InitMinimap(&gs->minimap, screen.width, screen.height);
	InitMissions(&gs->missions);
	InitShopPanel(&gs->shop);
	AddInvItem(&gs->inventory, NewInvItem(1, "Vary", 500, 2));
	AddInvItem(&gs->inventory, NewInvItem(2, "Hena", 700, 1));
	AddInvItem(&gs->inventory, NewInvItem(4, "Legume", 400, 1));

	InitDialogue(&gs->dialogue);
	// Dialogue test
	DialogueLine lines[] = {
		{ "Bonjour, étranger !", SPEAKER_NPC, false },
		{ "Tu cherches quelque chose ?", SPEAKER_NPC, false },
		{ "Oui, je cherche du Vary.", SPEAKER_PLAYER, false },
	};
	StartDialogue(&gs->dialogue, lines, 3);
}

void UpdateGameScreen(GameScreen *gs, Res *res, Screen screen, float dt)
{
	UpdateTime(&gs->time, res->dt);
	UpdateSun(&gs->sun, gs->time, screen);

	// Dialogue
    UpdateDialogue(&gs->dialogue, dt);
    if (IsDialogueActive(&gs->dialogue) && IsKeyPressed(KEY_SPACE)) {
        AdvanceDialogue(&gs->dialogue);
    }

    // Désactiver les contrôles joueur pendant un dialogue
    if (!IsDialogueActive(&gs->dialogue)) {
        UpdatePlayer(&gs->player, *gs->settings, dt);
    }

	UpdateNPCManager(&gs->npc_manager, dt);
	UpdateCamera2D(&gs->camera, gs->player, screen);	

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

	if (IsKeyPressed(KEY_F1))
		gs->weather.fog_active = !gs->weather.fog_active;
	if (IsKeyPressed(KEY_F2))
		gs->weather.rain_active = !gs->weather.rain_active;
	if (IsKeyPressed(KEY_F3))
		gs->weather.thunder_active = !gs->weather.thunder_active;
	if (IsKeyPressed(KEY_F4))
		gs->weather.smoke_active = !gs->weather.smoke_active;

	if (IsKeyPressed(gs->settings->key_quit))
		res->current_state = GAME_OVER_MENU;
}

void DrawGameScreen(const GameScreen *gs, const Res *res, Screen screen)
{
	(void)res;
	DrawSky(gs->time, screen, gs->sun);
	DrawSun(gs->sun);
	
	BeginMode2D(gs->camera);

	DrawRectangle(0, MAP_HEIGHT*0.8, MAP_WIDTH, MAP_HEIGHT - MAP_HEIGHT*0.8, DARKGRAY);

	for (int i = -1; i < MAP_WIDTH; i++) {
		DrawRectangle(i*100, (MAP_HEIGHT*0.9), 50, 10, WHITE);
	}
	
	DrawNPCManager(&gs->npc_manager);
	DrawPlayer(gs->player);

	
	EndMode2D();
	
	DrawDialogue(&gs->dialogue, screen.width, screen.height);
	DrawWeather((Weather *)&gs->weather);

	DrawRectangleRounded((Rectangle){20, 10, 200, 20}, 0.8f, 8, DARKGRAY);
	DrawRectangleRounded((Rectangle){20, 10, 100, 20}, 0.8f, 8, GREEN);
	DrawText(TextFormat("Vola : %d Ar", gs->data->money), 20, 40, 20, YELLOW);
	DrawTime(gs->time, screen);

	DrawMinimap(&gs->minimap, screen.width, screen.height);
	DrawInventoryUI(&gs->inventory);
	DrawMissionStatus(&gs->missions);
	DrawShopPanel(&gs->shop);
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
	gs->settings = NULL;
	gs->data = NULL;
}
