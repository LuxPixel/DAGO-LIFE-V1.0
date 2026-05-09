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
		InitWindow(screen_width, screen_height, GAME_TITLE);
	}

	RenderTexture2D canvas = LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
	SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR); // lissage

	LoadResources(&res);
	LoadData(&data);

	InitGameScreen(&game_screen, &settings, &data);

	InitLogoScreen(&logo_screen);
	InitIntro(&intro);
	InitOver(&over, VIRTUAL_WIDTH, VIRTUAL_HEIGHT);

	/* Init menu principal */
	InitMainMenu(&main_menu);

	if (res.audio_initialized)
	{
		PlayMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		res.music_manager->is_playing = true;
	}
	quit_game = false;

	float scale = 1.0f;
	Vector2 virtualMouse = {0};

	SetTargetFPS(60);
	while (!WindowShouldClose() && !quit_game)
	{
		screen_width = GetScreenWidth();
		screen_height = GetScreenHeight();
		dt = GetFrameTime();

		// Calcule l'échelle pour que le canvas rentre sans déformation
		scale = fminf((float)screen_width / VIRTUAL_WIDTH,
					  (float)screen_height / VIRTUAL_HEIGHT);

		// Offset de centrage pour l'affichage
		float offsetX = (screen_width - VIRTUAL_WIDTH * scale) * 0.5f;
		float offsetY = (screen_height - VIRTUAL_HEIGHT * scale) * 0.5f;

		// Conversion souris : position écran → position virtuelle
		Vector2 rawMouse = GetMousePosition();
		virtualMouse = (Vector2){
			(rawMouse.x - offsetX) / scale,
			(rawMouse.y - offsetY) / scale};

		// Remplacer l'ancienne affectation pour que tout le monde utilise la souris virtuelle
		res.mouse_pos = virtualMouse;

		res.camera.target.x = game_screen.player.position.x;
		if (res.audio_initialized)
		{
			UpdateMusicStream(res.music_manager->musics[res.music_manager->current_id]);
		}
		if (res.audio_initialized && res.music_manager)
			SetMusicVolume(res.music_manager->musics[res.music_manager->current_id], 0.3f);
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			UpdateLogoScreen(&logo_screen, &res, dt);
			break;
		case INTRO:
			UpdateIntro(&intro, &res, &main_menu, dt);
			break;
		case MAIN_MENU:
			UpdateMainMenu(&main_menu, dt, &res.current_state, &quit_game, res);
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
			if (UpdateSettingsUI(&settings_ui, res))
			{
				/* Retour au menu principal */
				UnloadSettingsUI(&settings_ui);
				InitMainMenu(&main_menu);
				res.current_state = MAIN_MENU;
			}
			break;
		case GAME_SCREEN:
			UpdateGameScreen(&game_screen, &res, dt);
			break;
		case GAME_OVER_MENU:
			UpdateOver(&over, &res, main_menu);
			break;
		}
		BeginTextureMode(canvas);
		// La caméra doit maintenant être pensée dans l'espace virtuel
		// On la recadre à chaque frame (car l'offset doit correspondre à la texture virtuelle)
		res.camera.offset = (Vector2){VIRTUAL_WIDTH / 2.0f, VIRTUAL_HEIGHT / 2.0f};
		res.camera.zoom = 1.0f; // on ne touche pas au zoom, tout est en pixels virtuels

		// Le target.x suit le joueur, target.y doit être une coordonnée monde, PAS screen_height
		// Ici, centre vertical fixe dans le monde. Tu peux le laisser à 0 ou ajuster.
		res.camera.target = (Vector2){game_screen.player.position.x, 0};
		ClearBackground(BLACK);
		switch (res.current_state)
		{
		case LOGO_SCREEN:
			DrawLogoScreen(logo_screen);
			break;
		case INTRO:
			DrawIntro(intro, VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
			break;
		case MAIN_MENU:
			DrawMainMenu(&main_menu, GetFontDefault(), VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
			break;
		case SETTINGS_SCREEN:
			DrawSettingsUI(&settings_ui, res);
			break;
		case GAME_SCREEN:
			DrawGameScreen(&game_screen, &res);
			break;
		case GAME_OVER_MENU:
			DrawOver(over);
			break;

		default:
			break;
		}
		EndTextureMode();
		// --- AFFICHAGE DE LA TEXTURE SUR L'ÉCRAN RÉEL ---
		BeginDrawing();
		ClearBackground(BLACK); // ou une couleur de fond pour les bandes
		Rectangle src = {0, 0, (float)canvas.texture.width, -(float)canvas.texture.height};
		Rectangle dst = {offsetX, offsetY, VIRTUAL_WIDTH * scale, VIRTUAL_HEIGHT * scale};
		DrawTexturePro(canvas.texture, src, dst, (Vector2){0, 0}, 0.0f, WHITE);
		EndDrawing();
	}

	/* Cleanup */
	UnloadLogoScreen(&logo_screen);
	UnloadIntro(&intro);
	UnloadOver(&over);
	UnloadGameScreen(&game_screen);
	if (res.audio_initialized)
	{
		UnloadAllAudios(res.music_manager); // streams d'abord
		CloseAudioDevice();					// device ensuite
	}
	CloseWindow();
	return (0);
}
