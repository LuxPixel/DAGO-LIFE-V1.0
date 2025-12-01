#ifndef DLF_H
#define DLF_H

#include "raylib.h"
#include "settings.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CONFIG_PATH    "assets/data/settings.cfg"

typedef struct Button {
	Rectangle rect;
	const char* text;
} Button;

typedef enum {
	FADE_IN,
	DISPLAY,
	FADE_OUT,
	DAGO_TEXT_ANIMATION,
	DAGO_TEXT_FADE,
	LOADING_BAR,
	READY_TO_START,
	GAME_SCREEN,
	GAME_OVER_MENU
} LoadingState;

typedef struct s_res {
	// VARIABLES (bool, str, int, ...)
	Rectangle rec_white;
	Rectangle rec_red;
	Rectangle rec_green;

	char text_to_show[20];

	// state
	LoadingState	current_state;

	// IMAGES
	Texture2D dago_life_image;
	Texture2D game_over_image;

	// AUDIOS
	Music bg_music;
} t_res;


// Resources management
void	LoadResources(t_res *res, int screen_width, int screen_height);
void	UnloadResources(t_res *res);

// Raylib functions
Texture2D	LoadTextureFromFile(const char *path);

// Mouse functions
void	ChangeSelect(Vector2 mouse_pos, const Button buttons[], int btn_count, int *selected_button);
int		MousePressed(Vector2 mouse_pos, const Button buttons[], int btn_count);

// Text functions
int	CenterTextPositionX(const char *text, int font_size, int screen_width);

#endif