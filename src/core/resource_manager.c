#include "../../includes/dlf.h"

const Resolution resolutions[3] = {
	{1024, 768, "1024x768"},
	{1280, 720, "1280x720"},
	{1920, 1080, "1920x1080"},
};

void LoadResources(Res *res)
{
	Screen screen;

	screen = res->screen;
	memset(res, 0, sizeof(Res));
	res->screen = screen;

	res->current_state = LOGO_SCREEN;

	/* Camera initialization */
	res->camera = (Camera2D){0};
	res->camera.offset = (Vector2){res->screen.width / 2, res->screen.height / 2};
	res->camera.target = (Vector2){res->screen.width / 2, res->screen.height / 2};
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
	
	res->dt = 0;
}

void UnloadResources(Res *res)
{
	if (res->music_manager)
		UnloadAllAudios(res->music_manager);
}
