#include "../../includes/dlf.h"

const t_resolution resolutions[3] = {
	{1024, 768, "1024x768"},
	{1280, 720, "1280x720"},
	{1920, 1080, "1920x1080"},
};

void LoadData(t_data *data)
{
	FILE *file = fopen(DATA_PATH, "rb");
	if (!file)
	{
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

void LoadResources(t_res *res, int screen_width, int screen_height)
{
	memset(res, 0, sizeof(t_res));

	res->current_state = LOGO_SCREEN;

	// Camera initialization
	res->camera = (Camera2D){0};
	res->camera.offset = (Vector2){screen_width / 2, screen_height / 2};
	res->camera.target = (Vector2){screen_width / 2, screen_height / 2};
	res->camera.zoom = 1.0f;

	res->audio_initialized = IsAudioDeviceReady();
	const char *playlist[] = {
		"assets/music/music_0.mp3",
		"assets/music/music_1.mp3",
		"assets/music/music_2.mp3"};
	if (res->audio_initialized)
		res->music_manager = InitAudioManager(playlist, 3);
	else
		TraceLog(LOG_WARNING, "AUDIO: Device initialization failed. Running without audio.");
}

void UnloadResources(t_res *res)
{
	if (res->audio_initialized)
		UnloadAllAudios(res->music_manager);
}
