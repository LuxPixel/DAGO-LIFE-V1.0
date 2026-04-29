#ifndef DLF_STRUCT_H
#define DLF_STRUCT_H

#include "raylib.h"
#include "settings.h"

typedef struct s_resolution
{
	int width;
	int height;
	const char *name;
} t_resolution;

typedef enum
{
	LOGO_SCREEN,
	INTRO,
	MAIN_MENU,
	GAME_SCREEN,
	SETTINGS_SCREEN,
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

typedef enum
{
	IDLE,
	WALK,
	RUN
} PlayerState;

typedef struct s_music_manager
{
	Music *musics;
	int musics_count;
	int current_id;
	float volume;
	bool is_playing;
	bool in_transition;
	float transition_time;
	float transition_duration;
} t_music_manager;

typedef struct s_res
{
	char text_to_show[20];

	GameState current_state;
	IntroState current_substate;

	Texture2D lux_company_logo;
	Texture2D raylib_logo;
	Texture2D cover_image;
	Texture2D game_over_image;

	Texture2D road;

	bool audio_initialized;
	t_music_manager *music_manager;
} t_res;

typedef struct s_data
{
	int life;
	int money;
} t_data;

typedef struct
{
	Vector2 position;
	PlayerState state;
	float speed;
	int direction;
	float anim_timer;
	float anim_period;
} Player;

typedef struct
{
	Rectangle rect;
	const char *text;
} Button;

// INVENTORY

typedef struct s_inv_item
{
	int id;
	char nom[50];
	int prix;
	int quantite;
	Texture2D image;
	struct s_inv_item *next;
} t_inv_item;

typedef struct s_inventory
{
	t_inv_item *items;
	int nb_items;
	int capacity;
	bool ui_open;
	Texture2D slot_texture;
} t_inventory;

// MINIMAP

typedef struct s_minimap
{
	bool active;
	Texture2D loc_tex;
	float loc_x;
	float loc_y;
	Color loc_color;
} t_minimap;

// SECONDARY MISSIONS

typedef struct s_mission
{
	int id;
	char nom[100];
	char description[256];
	bool completed;
	int reward;
	int required_item_id;
	int required_quantity;
} t_mission;

typedef struct s_mission_list
{
	t_mission missions[10];
	int count;
	bool ui_open;
} t_mission_list;

// SHOP PANEL

typedef enum
{
	PANEL_CLOSED,
	PANEL_BUY,
	PANEL_SELL,
	PANEL_TALK
} t_panel_state;

typedef struct s_panel_btn
{
	char *word;
	Color color;
	Rectangle rectangle;
	t_panel_state state;
	struct s_panel_btn *next;
} t_panel_btn;

typedef struct s_shop_panel
{
	bool active;
	t_panel_state current_state;
	t_panel_btn *buttons;
	Rectangle bg_rect;
} t_shop_panel;

typedef struct s_themes
{
    Color bg;
    Color panel;
    Color button;
    Color button_hover;
    Color text;
    Color accent;
    Color shadow;
    Font font;
} t_themes;

typedef struct s_settings
{
    int resolution_id;
    bool is_fullscreen;
    float volume;
    int left_touch;
    int right_touch;
} t_settings;

#endif
