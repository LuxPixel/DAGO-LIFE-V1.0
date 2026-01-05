#ifndef DLF_STRUCT_H
#define DLF_STRUCT_H

typedef enum { IDLE, WALK, RUN } PlayerState;

typedef struct {
    Vector2 position;
    PlayerState state;
    float speed;
    int direction;     
    float anim_timer;   
    float anim_period;  
} Player;

typedef struct {
    Vector2 position;
    int direction;     
    float timer;
    float patrol_range;
    float speed;
} NPC;

typedef struct {
    float cloud_offset;
    float light_level;
} Background;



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
	Texture2D lux_company_logo;
	Texture2D raylib_logo;
	Texture2D dago_life_image;
	Texture2D game_over_image;

	// AUDIOS
	Music bg_music;
} t_res;

#endif