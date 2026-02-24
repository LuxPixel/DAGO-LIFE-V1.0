#ifndef DLF_STRUCT_H
#define DLF_STRUCT_H

#include "raylib.h"

typedef struct s_resolution {
	int width;
	int height;
	const char *name;
} t_resolution;

typedef enum {
	LOGO_SCREEN,
	INTRO,
	GAME_SCREEN,
	GAME_OVER_MENU
} GameState;

typedef enum {
	PLAYER_WALK,
	GAME_NAME_ZOOM,
	GAME_READY_TO_START,
} IntroState;

typedef struct	s_music_manager {
	Music	*musics;
	int		musics_count;
	int		current_id;
	float	volume;
	bool	is_playing;
	bool	in_transition;
	float	transition_time;
	float	transition_duration;
} t_music_manager;

typedef struct s_res {
	char text_to_show[20];

	GameState	current_state;
	IntroState	current_substate;

	Texture2D lux_company_logo;
	Texture2D raylib_logo;
	Texture2D cover_image;
	Texture2D game_over_image;

	Texture2D		road;

	bool			audio_initialized;
	t_music_manager	*music_manager;
} t_res;

typedef struct	s_data {
	int life;
	int money;
} t_data;

typedef enum { IDLE, WALK, RUN } PlayerState;

typedef struct {
    Vector2 position;
    PlayerState state;
    float speed;
    int direction;     
    float anim_timer;   
    float anim_period;  
} Player;

typedef struct Button {
	Rectangle rect;
	const char* text;
} Button;

#endif
