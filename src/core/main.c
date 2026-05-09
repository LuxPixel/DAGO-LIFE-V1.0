#include "../../includes/dlf.h"

int main(void)
{
	SetTraceLogLevel(LOG_WARNING);

	t_res res;
	GameScreen game_screen;
	LogoScreen logo_screen;
	Intro intro;
	Over over;
	Settings settings;
	t_data data;
	t_main_menu main_menu;
	t_settings_ui settings_ui;
	float dt;
	bool quit_game;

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

	/* Get mouse position globally */
	res.mouse_pos = GetMousePosition();

	LoadResources(&res, screen_width, screen_height);
	LoadData(&data);

	InitGameScreen(&game_screen, &settings, &data,
				   screen_width, screen_height);

	InitLogoScreen(&logo_screen);
	InitIntro(&intro);
	InitOver(&over);

	/* Init menu principal */
	InitMainMenu(&main_menu);

	if (res.audio_initialized)
	{
		PlayMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		res.music_manager->is_playing = true;
	}
	quit_game = false;

	SetTargetFPS(60);
	while (!WindowShouldClose() && !quit_game)
	{
		screen_width = GetScreenWidth();
		screen_height = GetScreenHeight();
		dt = GetFrameTime();
		res.camera.target.x = game_screen.player.position.x;
		res.camera.target.y = screen_height / 2;
		if (res.audio_initialized)
		{
			UpdateMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		}
		SetMusicVolume(res.music_manager->musics[res.music_manager->current_id], 0.3);
		res.mouse_pos = GetMousePosition();
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			UpdateLogoScreen(&logo_screen, &res, dt);
			break;
		case INTRO:
			UpdateIntro(&intro, &res, &main_menu, dt);
			break;
		case MAIN_MENU:
			UpdateMainMenu(&main_menu, dt, &res.current_state, &quit_game);
			if (res.current_state == GAME_SCREEN)
			{
				game_screen.player.position.x = intro.player_x;
			}
			if (res.current_state == SETTINGS_SCREEN)
			{
				InitSettingsUI(&settings_ui, &settings);
			}
			break;
		case SETTINGS_SCREEN:
			if (UpdateSettingsUI(&settings_ui))
			{
				/* Retour au menu principal */
				UnloadSettingsUI(&settings_ui);
				InitMainMenu(&main_menu);
				res.current_state = MAIN_MENU;
			}
			break;
		case GAME_SCREEN:
			UpdateGameScreen(&game_screen, &res, dt,
							 screen_width, screen_height);
			break;
		case GAME_OVER_MENU:
			UpdateOver(&over, &res, main_menu);
			break;
		}
		BeginDrawing();
		ClearBackground(BLACK);
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			DrawLogoScreen(logo_screen);
			break;
		case INTRO:
			DrawIntro(intro);
			break;
		case MAIN_MENU:
			DrawMainMenu(&main_menu, GetFontDefault(), screen_width, screen_height);
			break;
		case SETTINGS_SCREEN:
			DrawSettingsUI(&settings_ui);
			break;
		case GAME_SCREEN:
			DrawGameScreen(&game_screen, &res,
						   screen_width, screen_height);
			break;
		case GAME_OVER_MENU:
			DrawOver(over);
			break;

		default:
			break;
		}
		EndDrawing();
	}

	/* Cleanup */
	UnloadLogoScreen(&logo_screen);
	UnloadIntro(&intro);
	UnloadOver(&over);
	UnloadGameScreen(&game_screen);
	UnloadResources(&res);
	if (res.audio_initialized)
		CloseAudioDevice();
	CloseWindow();
	return (0);
}
