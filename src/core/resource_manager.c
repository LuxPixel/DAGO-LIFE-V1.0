#include "../../includes/dlf.h"

void LoadResources(Res *res)
{
	Screen screen;

	screen = res->screen;
	memset(res, 0, sizeof(Res));
	res->screen = screen;

	res->current_state = LOGO_SCREEN;

	res->audio_initialized = IsAudioDeviceReady();
	const char *playlist[] = {
		"assets/music/music_0.mp3",
		"assets/music/music_1.mp3",
		"assets/music/music_2.mp3"};
	if (res->audio_initialized)
		res->music_manager = InitAudioManager(playlist, 3);
	else
		TraceLog(LOG_WARNING, AUDIO_TEXT_WARNING);
	
	res->dt = 0;
}

void UnloadResources(Res *res)
{
	if (res->music_manager)
		UnloadAllAudios(res->music_manager);
}
