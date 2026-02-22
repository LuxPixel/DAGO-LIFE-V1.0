#include "../includes/dlf.h"

int	main(void)
{
    SetTraceLogLevel(LOG_WARNING);
	Button		buttons[2] = {{(Rectangle){300, 400, 200, 50}, "Hilalao"},
				{(Rectangle){300, 460, 200, 50}, "Hiala"}};
	const int       resolutions[3][2] = {{800, 600}, {1024, 768}, {1280, 720}};

	t_res		res;
	Player		player;
	Settings	settings;
	t_time		time;
	t_sky		sky;
	t_sun		sun;
	t_data		data;
	float		cover_scale;
	float		alpha;
	float		scan_line_alpha;
	int			selected_button;
	Vector2		mouse_pos;
	float		dt;
	int			clicked;
	int			choice;

	LoadSettings(&settings);

	int     screen_width = resolutions[settings.resolution_id][0];
	int     screen_height = resolutions[settings.resolution_id][1];
	// int	screen_width = resolutions[settings.resolution_id].width;
	// int	screen_height = resolutions[settings.resolution_id].height;

	InitAudioDevice();
	res.audio_initialized = IsAudioDeviceReady();
	if (!res.audio_initialized) {
		TraceLog(LOG_WARNING, "AUDIO: Device initialization failed. Running without audio.");
	}

	if (settings.is_fullscreen) {
		SetConfigFlags(FLAG_WINDOW_HIDDEN);
		InitWindow(screen_width, screen_height, "DAGO LIFE");

		int monitor = GetCurrentMonitor();
		screen_width = GetMonitorWidth(monitor);
		screen_height = GetMonitorHeight(monitor);
		
		CloseWindow();

		InitWindow(screen_width, screen_height, "DAGO LIFE");
		ToggleFullscreen();
	}
	else {
		InitWindow(screen_width, screen_height, "DAGO LIFE");
	}
	InitTimeCycle(&time, &sky, &sun, screen_width, screen_height);
	LoadResources(&res);
	LoadData(&data);
	InitPlayer(&player, screen_width, screen_height);

	if (res.audio_initialized)
		PlayMusicStream(res.bg_music);
	cover_scale = 0.0f;
	alpha = 0.0f;
	scan_line_alpha = 0.5f;
	selected_button = 0;
	float player_x = 0;

	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		dt = GetFrameTime();
		if (res.audio_initialized) {
			UpdateMusicStream(res.bg_music);
			SetMusicVolume(res.bg_music, settings.volume);
		}
		mouse_pos = GetMousePosition();
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			if (AlphaFadingValue(0, 1, dt, 2, &alpha))
				res.current_state = INTRO;
			break ;
		case INTRO:
			switch (res.current_substate)
			{
			case PLAYER_WALK:
				if (player_x <= screen_width * 0.5)
					player_x += 100 * dt;
				else
					res.current_substate = GAME_NAME_ZOOM;
				break ;
			case GAME_NAME_ZOOM:
				if (cover_scale <= 0.5)
					cover_scale += 0.5 * dt;
				else
					res.current_substate = GAME_READY_TO_START;
				break ;
			case GAME_READY_TO_START:
				if (IsKeyPressed(KEY_SPACE))
				{
					res.current_state = GAME_SCREEN;
					player.position.x = player_x; // Synchronisation (Plug position)
				}
				break ;
			}
			break ;
		case GAME_SCREEN:
			UpdateTime(&time, dt);
			UpdateSky(&time, &sky);
			UpdateSun(&sun, time, screen_width, screen_height);
			UpdatePlayer(&player, screen_width, settings);
			if (IsKeyPressed(KEY_Q)) // Juste pour passer en GAME OVER
				res.current_state = GAME_OVER_MENU;
			break ;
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
					CloseAudioDevice();
					CloseWindow();
					return (0);
				}
			}
			break ;
		}
		BeginDrawing();
		ClearBackground(BLACK);
		if (res.current_state == LOGO_SCREEN)
		{
			DrawTextureEx(res.lux_company_logo, (Vector2){(screen_width
					- (res.lux_company_logo.width * 0.5f)) / 2, (screen_height
					- (res.lux_company_logo.height * 0.5f)) / 2}, 0.0f, 0.5f,
				Fade(WHITE, alpha));
		}
		else if (res.current_state == INTRO)
		{
			if (res.current_substate >= GAME_NAME_ZOOM) {
				DrawTextureEx(res.cover_image, (Vector2) {(screen_width
						- (res.cover_image.width * cover_scale)) / 2, (screen_height
						- (res.cover_image.height * cover_scale)) / 2}, 0.0f, cover_scale, WHITE);
			}
			DrawRectangle(player_x, screen_height - 100 - 40, 30, 80, RED);
			if (res.current_substate == GAME_READY_TO_START && (int)(GetTime() * 2) % 2 == 0)
				DrawText("Tsindrio ny <ESPACE> raha hanomboka", CenterTextPositionX("Tsindrio ny <ESPACE> raha hanomboka", 20, screen_width), screen_height - 20, 20, WHITE);
		}
		else if (res.current_state == GAME_SCREEN)
		{
			DrawSky(sky);
			DrawSun(sun);
			DrawTextureEx(res.road, (Vector2) { 0, screen_height - res.road.height }, 0, 1.0f, WHITE);
			DrawPlayer(player);
			DrawRectangleRounded((Rectangle){20, 10, 200, 20}, 0.8f, 8,
									DARKGRAY); // 20, 10, 200, 20, DARKGRAY
			DrawRectangleRounded((Rectangle){20, 10, 100, 20}, 0.8f, 8, GREEN);
			DrawText(TextFormat("Vola : %d Ar", data.money), 20, 40, 20, YELLOW);
			DrawTime(time);
		}
		else if (res.current_state == GAME_OVER_MENU)
		{
			DrawTexture(res.game_over_image, 0, 0, WHITE);
			for (int i = 0; i < 2; i++)
			{
				DrawRectangleRounded(buttons[i].rect, 0.60, 12,
					(i == selected_button) ? (Color){80, 80, 80,
					255} : (Color){130, 130, 130, 255});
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
	UnloadResources(&res);
	if (res.audio_initialized)
		CloseAudioDevice();
	CloseWindow();
	return (0);
}
