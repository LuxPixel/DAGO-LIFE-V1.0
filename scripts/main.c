#include "../includes/dlf.h"

int main(void)
{
	t_res res;
	Player player;
	Settings settings;
	t_time time;
	t_sky sky;
	t_sun sun;
	t_cloud layer_near[CLOUDS_COUNT];
	t_cloud layer_far[CLOUDS_COUNT];

	LoadSettings(&settings);

	const int resolutions[3][2] = {{800, 600}, {1024, 768}, {1280, 720}};
	const int screen_width = resolutions[settings.resolution_id][0];
	const int screen_height = resolutions[settings.resolution_id][1];

	InitAudioDevice();

	InitWindow(screen_width, screen_height, "DAGO LIFE");

	InitTimeCycle(&time, &sky, &sun, screen_width, screen_height);
	LoadResources(&res, screen_width, screen_height);
	InitPlayer(&player, screen_width, screen_height);
	InitClouds(layer_near, CLOUDS_COUNT, 0.1f, 0.3f, screen_width, screen_height);
	InitClouds(layer_near, CLOUDS_COUNT, 0.3f, 0.6f, screen_width, screen_height);

	PlayMusicStream(res.bg_music);

	int money = 1500;
	int life = 3;

	float alpha = 0.0f;
	int display_timer = 0;
	const int display_duration = 120;
	float loading_progress = 0.0f;
	const float loading_speed = 0.5f;

	const char *dago_text = "Dago Life";
	const int dago_text_len = strlen(dago_text);
	int letter_counter = 0;
	float letter_timer = 0.0f;
	const float letter_speed = 0.1f;
	float dago_alpha = 1.0f;

	float scan_line_alpha = 0.5f;
	bool text_visible = true;
	const float blink_speed = 0.5f;

	int loading_bar_width = screen_width / 2;
	int loading_bar_x = (screen_width - loading_bar_width) / 2;
	Rectangle loading_bar_background = {loading_bar_x, screen_height - 60, loading_bar_width, 20};

	Button buttons[2] = {
		{(Rectangle){300, 400, 200, 50}, "Hilalao"},
		{(Rectangle){300, 460, 200, 50}, "Hiala"}};
	int selected_button = 0;
	Vector2 mouse_pos = {0};

	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();
		UpdateMusicStream(res.bg_music);
		SetMusicVolume(res.bg_music, settings.volume);
		mouse_pos = GetMousePosition();
		switch (res.current_state)
		{
		case FADE_IN:
			alpha += 0.02f;
			if (alpha >= 1.0f)
			{
				alpha = 1.0f;
				res.current_state = DISPLAY;
				display_timer = 0;
			}
			break;

		case DISPLAY:
			display_timer++;
			if (display_timer >= display_duration)
			{
				res.current_state = FADE_OUT;
			}
			break;

		case FADE_OUT:
			alpha -= 0.02f;
			if (alpha <= 0.0f)
			{
				alpha = 0.0f;
				res.current_state = DAGO_TEXT_ANIMATION;
				letter_counter = 0;
			}
			break;

		case DAGO_TEXT_ANIMATION:
			letter_timer += dt;
			if (letter_timer >= letter_speed)
			{
				letter_counter++;
				letter_timer -= letter_speed;
			}
			if (letter_counter >= dago_text_len + 1)
			{
				letter_counter = dago_text_len + 1;
				res.current_state = DAGO_TEXT_FADE;
			}
			break;

		case DAGO_TEXT_FADE:
			dago_alpha -= 0.02f;
			if (dago_alpha <= 0.0f)
			{
				dago_alpha = 0.0f;
				res.current_state = LOADING_BAR;
			}
			break;

		case LOADING_BAR:
			loading_progress += loading_speed / 60.0f;
			if (loading_progress >= 1.0f)
			{
				loading_progress = 1.0f;
				res.current_state = READY_TO_START;
			}
			break;

		case READY_TO_START:
			text_visible = ((int)(GetTime() / blink_speed) % 2) == 0;
			if (IsKeyPressed(KEY_SPACE))
			{
				life = 3;
				res.current_state = GAME_SCREEN;
			}
			break;

		case GAME_SCREEN:
			UpdateTime(&time, dt);
			UpdateSky(&time, &sky);
			UpdatePlayer(&player, screen_width);
			UpdateClouds(layer_far, CLOUDS_COUNT, screen_width, screen_height);
			UpdateClouds(layer_near, CLOUDS_COUNT, screen_width, screen_height);

			if (IsKeyPressed(KEY_Q))
			{
				life--;
				if (life <= 0)
				{
					res.current_state = GAME_OVER_MENU;
				}
			}
			break;

		case GAME_OVER_MENU:
			ChangeSelect(mouse_pos, buttons, 2, &selected_button);
			if (IsKeyPressed(KEY_DOWN))
				selected_button = (selected_button + 1) % 2;
			if (IsKeyPressed(KEY_UP))
				selected_button = (selected_button + 1 + 2) % 2;

			int clicked = MousePressed(mouse_pos, buttons, 2);
			if (IsKeyPressed(KEY_ENTER) || clicked >= 0)
			{
				int choice = (clicked >= 0) ? clicked : selected_button;
				if (choice == 0)
				{
					life = 3;
					res.current_state = READY_TO_START;
				}
				else
				{
					CloseAudioDevice();
					CloseWindow();
					return 0;
				}
			}
			break;
		}

		BeginDrawing();

		ClearBackground(BLACK);

		if (res.current_state == FADE_IN || res.current_state == DISPLAY || res.current_state == FADE_OUT)
		{
			DrawTextureEx(res.lux_company_logo,
						  (Vector2){(screen_width - (res.lux_company_logo.width * 0.5f)) / 2, (screen_height - (res.lux_company_logo.height * 0.5f)) / 2},
						  0.0f, 0.5f, Fade(WHITE, alpha));
		}
		else if (res.current_state == DAGO_TEXT_ANIMATION)
		{
			strncpy(res.text_to_show, dago_text, letter_counter);

			DrawTextEx(GetFontDefault(), res.text_to_show,
					   (Vector2){CenterTextPositionX(dago_text, 40, screen_width), screen_height / 2 - 20},
					   40, 2, WHITE);
			DrawText("Made with", 10, screen_height - 30, 20, WHITE);
			DrawTextureEx(res.raylib_logo,
						  (Vector2){MeasureText("Made with", 20) + 10, screen_height - res.raylib_logo.height},
						  0.0f, 1.0f, WHITE);
		}
		else if (res.current_state == DAGO_TEXT_FADE)
		{
			DrawTextEx(GetFontDefault(), dago_text,
					   (Vector2){CenterTextPositionX(dago_text, 40, screen_width), screen_height / 2 - 20},
					   40, 2, Fade(WHITE, dago_alpha));
		}
		else if (res.current_state == LOADING_BAR)
		{

			DrawTexture(res.dago_life_image,
						(screen_width - res.dago_life_image.width) / 2,
						(screen_height - res.dago_life_image.height) / 2,
						WHITE);

			DrawText("Miandry...",
					 CenterTextPositionX("Miandry...", 20, screen_width),
					 screen_height - 100,
					 20,
					 WHITE);

			DrawRectangleRec(loading_bar_background, (Color){64, 64, 64, 255});
			DrawRectangle(loading_bar_background.x, loading_bar_background.y,
						  (int)(loading_progress * loading_bar_background.width), loading_bar_background.height,
						  (Color){0, 228, 48, 255});

			DrawRectangleLines(loading_bar_background.x, loading_bar_background.y,
							   loading_bar_background.width, loading_bar_background.height,
							   (Color){192, 192, 192, 255});
		}
		else if (res.current_state == READY_TO_START)
		{

			DrawTexture(res.dago_life_image,
						(screen_width - res.dago_life_image.width) / 2,
						(screen_height - res.dago_life_image.height) / 2,
						WHITE);

			if (text_visible)
			{
				DrawText("Tsindrio ny <ESPACE> raha hanomboka",
						 CenterTextPositionX("Tsindrio ny <ESPACE> raha hanomboka", 20, screen_width),
						 screen_height - 60,
						 20,
						 WHITE);
			}
		}
		else if (res.current_state == GAME_SCREEN)
		{
			DrawSky(sky);
			DrawSun(&sun);
			DrawClouds(layer_far, CLOUDS_COUNT);
			DrawClouds(layer_near, CLOUDS_COUNT);
			DrawPlayer(player);

			DrawText("life : ", 20, 20, 24, RED);

			for (int i = 0; i < life; i++)
			{
				DrawCircle(90 + i * 35, 35, 12, RED);
			}

			DrawText("Énergie :", 20, 70, 24, GREEN);

			DrawRectangle(140, 75, 120, 18, DARKGRAY);

			DrawRectangle(140, 75, 84, 18, GREEN);

			DrawText(TextFormat("Vola : %d Ar", money), 20, 110, 24, YELLOW);
			DrawTime(time);
		}
		else if (res.current_state == GAME_OVER_MENU)
		{
			DrawTexture(res.game_over_image, 0, 0, WHITE); // Affiche image game over

			for (int i = 0; i < 2; i++)
			{

				DrawRectangleRounded(buttons[i].rect, 0.60, 12, (i == selected_button) ? (Color){80, 80, 80, 255} : (Color){130, 130, 130, 255});

				if (i == selected_button)

					DrawRectangleRoundedLinesEx(buttons[i].rect, 0.60, 12, 5, GOLD);

				DrawText(buttons[i].text, buttons[i].rect.x + 40, buttons[i].rect.y + 15, 20, WHITE);
			}
		}

		for (int i = 0; i < screen_height; i += 2)
		{
			DrawLine(0, i, screen_width, i, Fade(BLACK, scan_line_alpha));
		}

		EndDrawing();
	}

	UnloadResources(&res);
	CloseAudioDevice();
	CloseWindow();

	return 0;
}
