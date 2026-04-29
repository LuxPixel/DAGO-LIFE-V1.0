#ifndef DLF_STRUCT_H
#define DLF_STRUCT_H

#include "raylib.h"
#include "settings.h"

typedef struct s_resolution {
	int width;
	int height;
	const char *name;
} t_resolution;

typedef enum {
	LOGO_SCREEN,
	INTRO,
	MAIN_MENU,
	SETTINGS_SCREEN,
	GAME_SCREEN,
	GAME_OVER_MENU
} GameState;

typedef struct {
	int   selected;        /* bouton sélectionné (0=Jouer, 1=Options, 2=Quitter) */
	float title_alpha;     /* fade-in du titre */
	float btn_alpha;       /* fade-in des boutons */
	float hover_anim[3];  /* animation hover de chaque bouton */
} t_main_menu;

typedef struct {
	Theme    theme;
	Settings *settings;
	bool     is_redefining_left;
	bool     is_redefining_right;
	bool     is_redefining_inventory;
	bool     is_redefining_minimap;
	bool     is_redefining_shop;
	bool     is_redefining_mission;
	bool     is_redefining_quit;
	bool     done;
	bool     applied;   /* true si l'utilisateur a cliqué Appliquer */
} t_settings_ui;

typedef enum {
	PLAYER_WALK,
	GAME_NAME_ZOOM,
	GAME_READY_TO_START,
} IntroState;

typedef struct s_res {
	char text_to_show[20];

	GameState	current_state;
	IntroState	current_substate;

	Texture2D lux_company_logo;
	Texture2D raylib_logo;
	Texture2D cover_image;
	Texture2D game_over_image;

	Texture2D road;

	Music bg_music;
	bool audio_initialized;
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

//weather

#define FOG_CLOUDS_COUNT    6
#define FOG_BULLES_PER_CLOUD 60
#define MAX_SMOKE_PARTICLES 200
#define MAX_RAIN_DROPS      350

typedef struct s_bulle {
	Vector2 offset;
	float   size;
	float   alpha;
} t_bulle;

typedef struct s_cloud {
	Vector2  pos;
	float    speed_x;
	float    speed_y;
	t_bulle  bulles[FOG_BULLES_PER_CLOUD];
} t_cloud;

typedef struct s_smoke_particle {
	Vector2 position;
	Vector2 velocity;
	float   size;
	float   alpha;
	float   wobble;
	bool    active;
} t_smoke_particle;

typedef struct s_rain_drop {
	Vector2 pos;
	float   speed;
	float   length;
} t_rain_drop;

typedef struct s_weather {
	bool             fog_active;
	t_cloud          fog_near[FOG_CLOUDS_COUNT];
	t_cloud          fog_far[FOG_CLOUDS_COUNT];

	bool             smoke_active;
	t_smoke_particle smoke[MAX_SMOKE_PARTICLES];
	Vector2          smoke_origin;

	bool             rain_active;
	t_rain_drop      rain[MAX_RAIN_DROPS];

	bool             thunder_active;
	float            thunder_timer;
	bool             lightning_flash;
	bool             lightning_draw;
	Sound            thunder_sound;
	bool             thunder_sound_loaded;
} t_weather;

//INVENTORY 

typedef struct s_inv_item {
	int                 id;
	char                nom[50];
	int                 prix;
	int                 quantite;
	Texture2D           image;
	struct s_inv_item   *next;
} t_inv_item;

typedef struct s_inventory {
	t_inv_item *items;
	int         nb_items;
	int         capacity;
	bool        ui_open;
	Texture2D   slot_texture;
} t_inventory;

//MINIMAP 

typedef struct s_minimap {
	bool      active;
	Texture2D loc_tex;
	float     loc_x;
	float     loc_y;
	Color     loc_color;
} t_minimap;

// SECONDARY MISSIONS

typedef struct s_mission {
	int     id;
	char    nom[100];
	char    description[256];
	bool    completed;
	int     reward;
	int     required_item_id;
	int     required_quantity;
} t_mission;

typedef struct s_mission_list {
	t_mission missions[10];
	int       count;
	bool      ui_open;
} t_mission_list;

//SHOP PANEL 

typedef enum {
	PANEL_CLOSED,
	PANEL_BUY,
	PANEL_SELL,
	PANEL_TALK
} t_panel_state;

typedef struct s_panel_btn {
	char              *word;
	Color             color;
	Rectangle         rectangle;
	t_panel_state     state;
	struct s_panel_btn *next;
} t_panel_btn;

typedef struct s_shop_panel {
	bool          active;
	t_panel_state current_state;
	t_panel_btn   *buttons;
	Rectangle     bg_rect;
} t_shop_panel;

#endif
