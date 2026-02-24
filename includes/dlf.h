#ifndef DLF_H
#define DLF_H

#include "raylib.h"
#include "dlf_struct.h"
#include "settings.h"
#include "timecycle.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define GAME_TITLE      "DAGO LIFE"

#define CONFIG_PATH     "assets/data/settings.cfg"
#define DATA_PATH       "assets/data/save.dlf"

extern const t_resolution resolutions[3];

//Player functions
void InitPlayer(Player *p, int screen_width, int screen_height);
void UpdatePlayer(Player *p, int screen_width, t_settings settings);
void DrawPlayer(Player p);

// Resources management
void	LoadResources(t_res *res);
void	UnloadResources(t_res *res);
void	LoadData(t_data *data);
void    SaveData(t_data *data);

// Audio Management
t_music_manager *InitAudioManager(const char **files, int nb_files, t_settings settings);
void    NextMusic(t_music_manager *music_manager);
void    UnloadAllAudios(t_music_manager *music_manager);

// Raylib functions
Texture2D	LoadTextureFromFile(const char *path);

// Mouse functions
void	ChangeSelect(Vector2 mouse_pos, const Button buttons[], int btn_count, int *selected_button);
int		MousePressed(Vector2 mouse_pos, const Button buttons[], int btn_count);

// Text functions
int	CenterTextPositionX(const char *text, int font_size, int screen_width);
int	CenterTextPositionY(int font_size, int screen_height);

// Key functions
const char *CheckKeyName(int key);

// Transition functions
bool	AlphaFadingValue(float min, float max, float dt, float factor, float *alpha);

#endif
