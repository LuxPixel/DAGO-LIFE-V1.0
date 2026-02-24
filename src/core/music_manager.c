#include "../../includes/dlf.h"

t_music_manager *InitAudioManager(const char **files, int nb_files, t_settings settings)
{
    t_music_manager *music_manager = malloc(sizeof(t_music_manager));
    if (!music_manager) return NULL;

    music_manager->musics_count = nb_files;
    music_manager->current_id   = 0;
    music_manager->volume       = settings.volume;
    music_manager->is_playing   = false;

    music_manager->musics = malloc(nb_files * sizeof(Music));
    for (int i = 0; i < nb_files; ++i) {
        music_manager->musics[i] = LoadMusicStream(files[i]);
    }

    return music_manager;
}

void    NextMusic(t_music_manager *music_manager)
{
    if (!music_manager || music_manager->musics_count == 0) return;

    if (music_manager->is_playing)
    {
        StopMusicStream(music_manager->musics[music_manager->current_id]);
    }

    music_manager->current_id = (music_manager->current_id + 1) % music_manager->musics_count;

    SetMusicVolume(music_manager->musics[music_manager->current_id], music_manager->volume);
    if (music_manager->is_playing)
    {
        PlayMusicStream(music_manager->musics[music_manager->current_id]);
    }
}

void    UnloadAllAudios(t_music_manager *music_manager)
{
    if (!music_manager) return;

    for (int i = 0; i < music_manager->musics_count; ++i) {
        UnloadMusicStream(music_manager->musics[i]);
    }
    free(music_manager->musics);
    free(music_manager);
}
