#ifndef DLF_STRUCT_H
#define DLF_STRUCT_H

#define TARGET_FPS 60

#include "raylib.h"
#include "settings.h"

typedef struct
{
	int width;
	int height;
	const char *name;
} Resolution;

typedef struct
{
	int width;
	int height;
} Screen;

typedef enum
{
	LOGO_SCREEN,
	INTRO,
	MAIN_MENU,
	GAME_SCREEN,
	SETTINGS_SCREEN,
	GAME_OVER_MENU
} GameState;

typedef struct
{
	int selected;		 // bouton sélectionné (0=Jouer, 1=Options, 2=Quitter)
	float title_alpha;	 // fade-in du titre
	float btn_alpha;	 // fade-in des boutons
	float hover_anim[3]; // animation hover de chaque bouton
} MainMenu;

typedef struct
{
	Theme theme;
	Settings *settings;
	bool is_redefining_left;
	bool is_redefining_right;
	bool is_redefining_inventory;
	bool is_redefining_minimap;
	bool is_redefining_shop;
	bool is_redefining_mission;
	bool is_redefining_quit;
	bool done;
	bool applied; // true si l'utilisateur a cliqué Appliquer
} SettingsUI;

typedef enum
{
	IDLE,
	WALK,
	RUN
} PlayerState;

typedef struct
{
	Music *musics;
	int musics_count;
	int current_id;
	float volume;
	bool is_playing;
	bool in_transition;
	float transition_time;
	float transition_duration;
} MusicManager;

typedef struct
{
	Screen screen; // store of screen size
	Camera2D camera; // init main camera

	Vector2 mouse_pos; // Store mouse position
	GameState current_state; // Store game current state

	bool audio_initialized; // audio checker
	MusicManager *music_manager; // Store all musics manager

	float dt; // Delta time
} Res;

typedef struct
{
	int life;
	int money;
} Data;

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

typedef struct Item
{
	int id;
	char nom[50];
	int prix;
	int quantite;
	Texture2D image;
	struct Item *next;
} Item;

typedef struct
{
	Item *items;
	int nb_items;
	int capacity;
	bool ui_open;
	Texture2D slot_texture;
} Inventory;

// MINIMAP

typedef struct
{
	bool active;
	Texture2D loc_tex;
	float loc_x;
	float loc_y;
	Color loc_color;
} Minimap;

// SECONDARY MISSIONS

typedef struct {
	int id;
	char nom[100];
	char description[256];
	bool completed;
	int reward;
	int required_item_id;
	int required_quantity;
} Mission;

typedef struct
{
	Mission missions[10];
	int count;
	bool ui_open;
} MissionList;

// SHOP PANEL

typedef enum
{
	PANEL_CLOSED,
	PANEL_BUY,
	PANEL_SELL,
	PANEL_TALK
} PanelState;

typedef struct PanelButton
{
	char *word;
	Color color;
	Rectangle rectangle;
	PanelState state;
	struct PanelButton *next;
} PanelButton;

typedef struct
{
	bool active;
	PanelState current_state;
	PanelButton *buttons;
	Rectangle bg_rect;
} ShopPanel;

typedef struct
{
	Color bg;
	Color panel;
	Color button;
	Color button_hover;
	Color text;
	Color accent;
	Color shadow;
	Font font;
} Themes;

#endif
