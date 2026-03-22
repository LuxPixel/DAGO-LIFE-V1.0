#include "../../includes/dlf.h"

const t_resolution resolutions[3] = {
    {800, 600, "800x600"},
    {1024, 768, "1024x768"},
    {1280, 720, "1280x720"}
};

void	LoadData(t_data *data)
{
	FILE *file = fopen(DATA_PATH, "rb");
	if (!file) {
		data->life = 100;
		data->money = 1500;

		SaveData(data);
		return;
	}

	size_t ret;
	ret = fread(&data->life, sizeof(int), 1, file);
	ret = fread(&data->money, sizeof(int), 1, file);
	(void)ret;

	fclose(file);
}

void SaveData(t_data *data)
{
	FILE *file = fopen(DATA_PATH, "wb");
	if (!file)
		return;
	
	size_t ret;
	ret = fwrite(&data->life, sizeof(int), 1, file);
	ret = fwrite(&data->money, sizeof(int), 1, file);
	(void)ret;

	fclose(file);
}

void	LoadResources(t_res *res)
{
	memset(res, 0, sizeof(t_res));

	res->current_state = LOGO_SCREEN;

	res->raylib_logo = LoadTextureFromFile("assets/images/raylib_logo.png");
	res->lux_company_logo = LoadTextureFromFile("assets/images/lux_company_logo.png");
	res->cover_image = LoadTextureFromFile("assets/images/dago_life_cover.png");
	res->game_over_image = LoadTextureFromFile("assets/images/game_over.png");

	res->road = LoadTextureFromFile("assets/images/road_00.png");

	res->audio_initialized = IsAudioDeviceReady();
	const char *playlist[] = {
		"assets/music/music_0.mp3",
		"assets/music/music_1.mp3",
		"assets/music/music_2.mp3"
	};
	if (res->audio_initialized)
		res->music_manager = InitAudioManager(playlist, 3);
	else
		TraceLog(LOG_WARNING, "AUDIO: Device initialization failed. Running without audio.");
}

void	UnloadResources(t_res *res)
{
	UnloadTexture(res->raylib_logo);
	UnloadTexture(res->lux_company_logo);
	UnloadTexture(res->cover_image);
	UnloadTexture(res->game_over_image);

	UnloadTexture(res->road);

	if (res->audio_initialized)
		UnloadAllAudios(res->music_manager);
}
