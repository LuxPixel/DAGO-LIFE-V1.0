#include "../../includes/dlf.h"

static void DrawRoad(Texture2D road, int screen_height, int screen_width)
{
	int height = screen_height * 0.36f;
	Rectangle src = {0, 0, road.width, road.height};
	Rectangle dst = {0, screen_height - height, screen_width, height};

	DrawTexturePro(road, src, dst, (Vector2){0, 0}, 0, WHITE);
}

int main(void)
{
	SetTraceLogLevel(LOG_WARNING);
	Button		buttons[2] = {{(Rectangle){300, 400, 200, 50}, "Hilalao"},
				{(Rectangle){300, 460, 200, 50}, "Hiala"}};

	t_res		res;
	Player		player;
	Settings	settings;
	t_time		time;
	t_sun		sun;
	t_data		data;
	t_weather	weather;
	t_inventory	inventory;
	t_minimap	minimap;
	t_mission_list	missions;
	t_shop_panel	shop;
	t_main_menu	main_menu;
	t_settings_ui	settings_ui;
	float		cover_scale;
	float		alpha;
	float		scan_line_alpha;
	int		selected_button;
	Vector2		mouse_pos;
	float		dt;
	int		clicked;
	int		choice;
	bool		quit_game;

	LoadSettings(&settings);

	int screen_width = resolutions[settings.resolution_id].width;
	int screen_height = resolutions[settings.resolution_id].height;

	InitAudioDevice();

	if (settings.is_fullscreen)
	{
		SetConfigFlags(FLAG_WINDOW_HIDDEN);
		InitWindow(screen_width, screen_height, GAME_TITLE);

		int monitor = GetCurrentMonitor();
		screen_width = GetMonitorWidth(monitor);
		screen_height = GetMonitorHeight(monitor);

		CloseWindow();

		InitWindow(screen_width, screen_height, GAME_TITLE);
		ToggleFullscreen();
	}
	else
	{
		InitWindow(screen_width, screen_height, "DAGO LIFE");
	}
	InitTimeCycle(&time, &sun, screen_width, screen_height);
	LoadResources(&res);
	LoadData(&data);
	InitPlayer(&player, screen_width, screen_height);

	/* Init new modules */
	InitWeather(&weather);
	InitInventory(&inventory, 10);
	InitInventoryUI(&inventory);
	InitMinimap(&minimap, screen_width, screen_height);
	InitMissions(&missions);
	InitShopPanel(&shop);

	/* Init menu principal */
	InitMainMenu(&main_menu);

	/* Add some default items to inventory */
	AddInvItem(&inventory, NewInvItem(1, "Vary", 500, 2));
	AddInvItem(&inventory, NewInvItem(2, "Hena", 700, 1));
	AddInvItem(&inventory, NewInvItem(4, "Legume", 400, 1));

	if (res.audio_initialized)
	{
		PlayMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		res.music_manager->is_playing = true;
	}
	cover_scale = 0.0f;
	alpha = 0.0f;
	scan_line_alpha = 0.5f;
	selected_button = 0;
	float player_x = 0;
	quit_game = false;

	SetTargetFPS(60);
	while (!WindowShouldClose() && !quit_game)
	{
		screen_width = GetScreenWidth();
		screen_height = GetScreenHeight();
		dt = GetFrameTime();
		if (res.audio_initialized)
		{
			UpdateMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		}
		SetMusicVolume(res.music_manager->musics[res.music_manager->current_id], 0.3);
		mouse_pos = GetMousePosition();
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			if (AlphaFadingValue(0, 1, dt, 2, &alpha))
				res.current_state = INTRO;
			break;
		case INTRO:
			switch (res.current_substate)
			{
			case PLAYER_WALK:
				if (player_x <= screen_width * 0.5)
					player_x += ((screen_width * 0.5) / 5) * dt;
				else
					res.current_substate = GAME_NAME_ZOOM;
				break;
			case GAME_NAME_ZOOM:
				NextMusic(res.music_manager);
				if (cover_scale <= 0.5)
					cover_scale += 0.5 * dt;
				else
					res.current_substate = GAME_READY_TO_START;
				break;
			case GAME_READY_TO_START:
				if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
				{
					res.current_state = MAIN_MENU;
					InitMainMenu(&main_menu);
				}
				break;
			}
			break ;
		case MAIN_MENU:
			UpdateMainMenu(&main_menu, dt, &res.current_state, &quit_game);
			if (res.current_state == GAME_SCREEN) {
				player.position.x = player_x;
			}
			if (res.current_state == SETTINGS_SCREEN) {
				InitSettingsUI(&settings_ui, &settings);
			}
			break ;
		case SETTINGS_SCREEN:
			if (UpdateSettingsUI(&settings_ui)) {
				/* Retour au menu principal */
				UnloadSettingsUI(&settings_ui);
				InitMainMenu(&main_menu);
				res.current_state = MAIN_MENU;
			}
			break ;
		case GAME_SCREEN:
			UpdateTime(&time, dt);
			UpdateSun(&sun, time, screen_width, screen_height);
			UpdatePlayer(&player, screen_width, settings);

			/* Update new modules */
			UpdateWeather(&weather, dt);
			UpdateInventoryUI(&inventory, &settings);
			UpdateMinimap(&minimap, player.position.x,
				screen_width, screen_height, &settings);
			UpdateShopPanel(&shop, &settings);
			CheckMissionProgress(&missions, &inventory, &data.money);

			/* Toggle weather effects with keys */
			if (IsKeyPressed(KEY_F1))
				weather.fog_active = !weather.fog_active;
			if (IsKeyPressed(KEY_F2))
				weather.rain_active = !weather.rain_active;
			if (IsKeyPressed(KEY_F3))
				weather.thunder_active = !weather.thunder_active;
			if (IsKeyPressed(KEY_F4))
				weather.smoke_active = !weather.smoke_active;

			if (IsKeyPressed(settings.key_quit))
				res.current_state = GAME_OVER_MENU;
			break;
		case GAME_OVER_MENU:
			ChangeSelect(mouse_pos, buttons, 2, &selected_button);
			if (IsKeyPressed(KEY_DOWN))
				selected_button = (selected_button + 1) % 2;
			if (IsKeyPressed(KEY_UP))
				selected_button = (selected_button + 1 + 2) % 2;
			clicked = MousePressed(mouse_pos, buttons, 2);
			if (IsKeyPressed(KEY_ENTER) || clicked >= 0)
			{
				choice = (clicked >= 0) ? clicked : selected_button;
				if (choice == 0)
					res.current_state = GAME_SCREEN;
				else
				{
					/* Retour au menu principal plutôt que quitter */
					InitMainMenu(&main_menu);
					res.current_state = MAIN_MENU;
				}
			}
			break;
		}
		BeginDrawing();
		ClearBackground(BLACK);
		if (res.current_state == LOGO_SCREEN)
		{
			DrawTextureEx(res.lux_company_logo, (Vector2){(screen_width - (res.lux_company_logo.width * 0.5f)) / 2, (screen_height - (res.lux_company_logo.height * 0.5f)) / 2}, 0.0f, 0.5f,
						  Fade(WHITE, alpha));
		}
		else if (res.current_state == INTRO)
		{
			if (res.current_substate >= GAME_NAME_ZOOM)
			{
				DrawTextureEx(res.cover_image, (Vector2){(screen_width - (res.cover_image.width * cover_scale)) / 2, (screen_height - (res.cover_image.height * cover_scale)) / 2}, 0.0f, cover_scale, WHITE);
			}
			DrawRectangle(player_x, screen_height - 100 - 40, 30, 80, RED);
			if (res.current_substate == GAME_READY_TO_START && (int)(GetTime() * 2) % 2 == 0)
				DrawText("Tsindrio ny <ENTREE> raha hanomboka",
					CenterTextPositionX("Tsindrio ny <ENTREE> raha hanomboka", 20, screen_width),
					screen_height - 20, 20, WHITE);
		}
		else if (res.current_state == MAIN_MENU)
		{
			DrawMainMenu(&main_menu, GetFontDefault(), screen_width, screen_height);
		}
		else if (res.current_state == SETTINGS_SCREEN)
		{
			DrawSettingsUI(&settings_ui);
		}
		else if (res.current_state == GAME_SCREEN)
		{
			DrawSky(time /*, sky*/);
			DrawSun(sun);
			DrawRoad(res.road, screen_height, screen_width);
			DrawPlayer(player);

			/* Draw weather effects */
			DrawWeather(&weather);

			/* HUD */
			DrawRectangleRounded((Rectangle){20, 10, 200, 20}, 0.8f, 8,
							DARKGRAY);
			DrawRectangleRounded((Rectangle){20, 10, 100, 20}, 0.8f, 8, GREEN);
			DrawText(TextFormat("Vola : %d Ar", data.money), 20, 40, 20, YELLOW);
			DrawTime(time);

			/* Draw new UI modules */
			DrawMinimap(&minimap, screen_width, screen_height);
			DrawInventoryUI(&inventory);
			DrawMissionStatus(&missions, &settings);
			DrawShopPanel(&shop);

			/* Help text */
			DrawText(TextFormat("[%s] Inventaire  [%s] Missions  [%s] Minimap  [%s] Boutique  [%s] Quitter", 
					CheckKeyName(settings.key_inventory), 
					CheckKeyName(settings.key_mission),
					CheckKeyName(settings.key_minimap),
					CheckKeyName(settings.key_shop),
					CheckKeyName(settings.key_quit)),
				10, screen_height - 18, 12, (Color){200, 200, 200, 150});
		}
		else if (res.current_state == GAME_OVER_MENU)
		{
			DrawTexture(res.game_over_image, 0, 0, WHITE);
			for (int i = 0; i < 2; i++)
			{
				DrawRectangleRounded(buttons[i].rect, 0.60, 12,
									 (i == selected_button) ? (Color){80, 80, 80,
																	  255}
															: (Color){130, 130, 130, 255});
				if (i == selected_button)
					DrawRectangleRoundedLinesEx(buttons[i].rect, 0.60, 12, 5,
												GOLD);
				DrawText(buttons[i].text, buttons[i].rect.x + 40,
						 buttons[i].rect.y + 15, 20, WHITE);
			}
		}
		for (int i = 0; i < screen_height; i += 2)
		{
			DrawLine(0, i, screen_width, i, Fade(BLACK, scan_line_alpha));
		}
		EndDrawing();
	}

	/* Cleanup */
	FreeShopPanel(&shop);
	FreeInventory(&inventory);
	UnloadInventoryUI(&inventory);
	UnloadMinimap(&minimap);
	UnloadWeather(&weather);
	UnloadResources(&res);
	if (res.audio_initialized)
		CloseAudioDevice();
	CloseWindow();
	return (0);
}
