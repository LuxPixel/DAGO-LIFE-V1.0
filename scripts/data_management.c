#include "../includes/dlf.h"

void	LoadResources(t_res *res, int screen_width, int screen_height)
{
	// MG FLAG VARIABLES
	int flag_width = screen_width * 0.25;
	int flag_height = screen_height * 0.2;
	int flag_x = (screen_width - flag_width) / 2;
	int flag_y = (screen_height - flag_height) / 2 - (flag_height / 2);
	res->rec_white = (Rectangle){flag_x, flag_y, flag_width / 3, flag_height};
	res->rec_red = (Rectangle){flag_x + flag_width / 3, flag_y, flag_width * 2 / 3, flag_height / 2};
	res->rec_green = (Rectangle){flag_x + flag_width / 3, flag_y + flag_height / 2, flag_width * 2 / 3, flag_height / 2};

	memset(res->text_to_show, 0, sizeof(res->text_to_show));

	res->current_state = FADE_IN;

	res->raylib_logo = LoadTextureFromFile("assets/images/raylib_logo.png");
	res->lux_company_logo = LoadTextureFromFile("assets/images/lux_company_logo.jpg");
	res->dago_life_image = LoadTextureFromFile("assets/images/dago_life.png");
	res->game_over_image = LoadTextureFromFile("assets/images/game_over.jpg");
	
	res->bg_music = LoadMusicStream("assets/music/story.mp3");
}

void	UnloadResources(t_res *res)
{
	UnloadTexture(res->dago_life_image);
	UnloadTexture(res->game_over_image);

	UnloadMusicStream(res->bg_music);
}