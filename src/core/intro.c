#include "../../includes/dlf.h"

void InitIntro(Intro *intro)
{
	intro->current_substate = PLAYER_WALK;
	intro->cover_image = LoadTextureFromFile("assets/images/dago_life_cover.png");
	intro->player_x = 0.0f;
	intro->cover_scale = 0.0f;
}

void UpdateIntro(Intro *intro, t_res *res, t_main_menu *main_menu, float dt)
{
	switch (intro->current_substate)
	{
	case PLAYER_WALK:
		if (intro->player_x <= VIRTUAL_WIDTH * 0.5)
			intro->player_x += ((VIRTUAL_WIDTH * 0.5) / 5) * dt;
		else
			intro->current_substate = GAME_NAME_ZOOM;
		break;
	case GAME_NAME_ZOOM:
		NextMusic(res->music_manager);
		if (intro->cover_scale <= 0.5)
			intro->cover_scale += 0.5 * dt;
		else
			intro->current_substate = GAME_READY_TO_START;
		break;
	case GAME_READY_TO_START:
		if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
		{
			res->current_state = MAIN_MENU;
			InitMainMenu(main_menu);
		}
		break;
	}
}

void DrawIntro(Intro intro, int vw, int vh)
{
    if (intro.current_substate >= GAME_NAME_ZOOM)
    {
        DrawTextureEx(intro.cover_image,
            (Vector2){(vw - intro.cover_image.width * intro.cover_scale) / 2,
                      (vh - intro.cover_image.height * intro.cover_scale) / 2},
            0.0f, intro.cover_scale, WHITE);
    }
    DrawRectangle(intro.player_x, vh - 140, 30, 80, RED);
    if (intro.current_substate == GAME_READY_TO_START && (int)(GetTime() * 2) % 2 == 0)
        DrawText("Tsindrio ny <ENTREE> raha hanomboka",
            CenterTextPositionX("Tsindrio ny <ENTREE> raha hanomboka", 20, vw),
            vh - 24, 20, WHITE);
}

void UnloadIntro(Intro *intro)
{
	UnloadTexture(intro->cover_image);
}
