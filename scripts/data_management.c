#include "../includes/dlf.h"

void	LoadResources(t_res *res) /*int screen_width, int screen_height*/
{
	memset(res->text_to_show, 0, sizeof(res->text_to_show));

	res->current_state = LOGO_SCREEN;

	res->raylib_logo = LoadTextureFromFile("assets/images/raylib_logo.png");
	res->lux_company_logo = LoadTextureFromFile("assets/images/lux_company_logo.jpg");
	res->cover_image = LoadTextureFromFile("assets/images/dago_life_cover.png");
	res->game_over_image = LoadTextureFromFile("assets/images/game_over.jpg");
	
	res->bg_music = LoadMusicStream("assets/music/story.mp3");
}

void	UnloadResources(t_res *res)
{
	UnloadTexture(res->raylib_logo);
	UnloadTexture(res->lux_company_logo);
	UnloadTexture(res->cover_image);
	UnloadTexture(res->game_over_image);

	UnloadMusicStream(res->bg_music);
}
