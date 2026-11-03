#include "../../includes/dlf.h"

void InitIntro(Intro *intro)
{
	intro->current_substate = PLAYER_WALK;
	Image cover_img = LoadImage("assets/images/cover_image.png");
	intro->cover_image = LoadTextureFromImage(cover_img);
	UnloadImage(cover_img);
	intro->player_x = 0.0f;
	intro->cover_scale = 0.0f;
}

void UpdateIntro(Intro *intro, Res *res, MainMenu *main_menu)
{
	switch (intro->current_substate)
	{
	case PLAYER_WALK:
		if (intro->player_x <= GetScreenWidth() * 0.5)
			intro->player_x += ((GetScreenWidth() * 0.5) / 5) * res->dt;
		else
			intro->current_substate = GAME_NAME_ZOOM;
		break;
	case GAME_NAME_ZOOM:
		if (res->audio_initialized && res->music_manager)
			NextMusic(res->music_manager);
		if (intro->cover_scale <= INTRO_MAX_SCALE)
			intro->cover_scale += 0.5 * res->dt;
		else
			intro->current_substate = GAME_READY_TO_START;
		break;
	case GAME_READY_TO_START:
		if (IsKeyPressed(KEY_ENTER))
		{
			res->current_state = MAIN_MENU;
			InitMainMenu(main_menu);
		}
		break;
	}
}

void DrawIntro(Intro intro)
{
	if (intro.current_substate >= GAME_NAME_ZOOM)
	{
		DrawTextureEx(intro.cover_image, (Vector2){(GetScreenWidth() - (intro.cover_image.width * intro.cover_scale)) / 2, (GetScreenHeight() - (intro.cover_image.height * intro.cover_scale)) / 2}, 0.0f, intro.cover_scale, WHITE);
	}
	DrawRectangle(intro.player_x, GetScreenHeight() - 100 - 40, 30, 80, RED);
	if (intro.current_substate == GAME_READY_TO_START && (int)(GetTime() * 2) % 2 == 0)
		DrawText(GAME_READY_TEXT,
				 CenterTextPositionX(GAME_READY_TEXT, 20, GetScreenWidth()),
				 GetScreenHeight() - 20, 20, WHITE);
}

void UnloadIntro(Intro *intro)
{
	UnloadTexture(intro->cover_image);
}
