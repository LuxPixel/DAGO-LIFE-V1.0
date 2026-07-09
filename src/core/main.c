#include "../../includes/dlf.h"

int main(void)
{
	SetTraceLogLevel(LOG_WARNING);

	Res res;
	GameScreen game_screen;
	LogoScreen logo_screen;
	Intro intro;
	Over over;
	Settings settings;
	Data data;
	MainMenu main_menu;
	SettingsUI settings_ui;
	bool quit_game;

	LoadSettings(&settings);

	res.screen = (Screen){resolutions[settings.resolution_id].width,
				resolutions[settings.resolution_id].height};
	InitAudioDevice();

	if (settings.is_fullscreen)
	{
		SetConfigFlags(FLAG_WINDOW_HIDDEN);
		InitWindow(res.screen.width, res.screen.height, GAME_TITLE);

		int monitor = GetCurrentMonitor();
		res.screen.width = GetMonitorWidth(monitor);
		res.screen.height = GetMonitorHeight(monitor);

		CloseWindow();

		InitWindow(res.screen.width, res.screen.height, GAME_TITLE);
		ToggleFullscreen();
	}
	else
	{
		InitWindow(res.screen.width, res.screen.height, GAME_TITLE);
	}

	/* Get mouse position globally */
	res.mouse_pos = GetMousePosition();

	LoadResources(&res);
	LoadData(&data);

	InitGameScreen(&game_screen, &settings, &data, res.screen);

	InitLogoScreen(&logo_screen);
	InitIntro(&intro);
	InitOver(&over, res);

	/* Init menu principal */
	InitMainMenu(&main_menu);

	if (res.audio_initialized && res.music_manager)
	{
		PlayMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		res.music_manager->is_playing = true;
	}
	quit_game = false;

	SetTargetFPS(TARGET_FPS);
	while (!WindowShouldClose() && !quit_game)
	{
		if (IsWindowResized()) {
			res.screen.width = GetScreenWidth();
			res.screen.height = GetScreenHeight();
		}
		res.dt = GetFrameTime();
		// if (res.audio_initialized && res.music_manager)
		// {
		// 	UpdateMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		// 	if (res.music_manager->volume != settings.volume) {
		// 		res.music_manager->volume = settings.volume;
		// 		SetMusicVolume(res.music_manager->musics[res.music_manager->current_id],
		// 				   settings.volume);
		// 	}
		// }
		res.mouse_pos = GetMousePosition();
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			UpdateLogoScreen(&logo_screen, &res);
			break;
		case INTRO:
			UpdateIntro(&intro, &res, &main_menu);
			break;
		case MAIN_MENU:
			UpdateMainMenu(&main_menu, res.dt, &res.current_state, &quit_game);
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
			// res.camera.target.x = game_screen.player.position.x;
			// res.camera.target.y = game_screen.player.position.y;
			// res.camera.offset.x = res.screen.width / 2;
			// res.camera.offset.y = res.screen.height / 2;
			UpdateGameScreen(&game_screen, &res, res.screen);
			break;
		case GAME_OVER_MENU:
			UpdateOver(&over, &res, &main_menu);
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
			DrawMainMenu(&main_menu, GetFontDefault(), res.screen);
			break;
		case SETTINGS_SCREEN:
			DrawSettingsUI(&settings_ui);
			break;
		case GAME_SCREEN:
			DrawGameScreen(&game_screen, &res, res.screen);
			break;
		case GAME_OVER_MENU:
			DrawOver(over, res);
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
