#ifndef DLF_H
#define DLF_H

#include "raylib.h"
#include "dlf_struct.h"
#include "settings.h"
#include "timecycle.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CONFIG_PATH     "assets/data/settings.cfg"
#define DATA_PATH       "assets/data/save.dlf"

// const t_resolution resolutions[3] = {
//     {800, 600, "800x600"},
//     {1024, 768, "1024x768"},
//     {1280, 720, "1280x720"}
// };

//Player functions
void InitPlayer(Player *p, int screen_width, int screen_height);
void UpdatePlayer(Player *p, int screen_width);
void DrawPlayer(Player p);

// Resources management
void	LoadResources(t_res *res); /*int screen_width, int screen_height*/
void	UnloadResources(t_res *res);
void	LoadData(t_data *data);
void    SaveData(t_data *data);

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
