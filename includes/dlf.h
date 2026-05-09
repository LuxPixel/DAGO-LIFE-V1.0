#ifndef DLF_H
#define DLF_H

#include "raylib.h"
#include "dlf_struct.h"
#include "timecycle.h"
#include "settings.h"
#include "game_screen.h"
#include "settings_menu.h"
#include "logo_screen.h"
#include "intro.h"
#include "over.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define GAME_TITLE "DAGO LIFE"

#define CONFIG_PATH "assets/data/settings.cfg"
#define DATA_PATH "assets/data/save.dlf"

#define VIRTUAL_WIDTH 1920
#define VIRTUAL_HEIGHT 1080

extern const t_resolution resolutions[3];

// Player functions
void InitPlayer(Player *p, int screen_width, int screen_height);
void UpdatePlayer(Player *p, int screen_width, Settings settings);
void DrawPlayer(Player p);

// Resources management
void LoadResources(t_res *res);
void UnloadResources(t_res *res);
void LoadData(t_data *data);
void SaveData(t_data *data);

// Audio Management
t_music_manager *InitAudioManager(const char **files, int nb_files);
void NextMusic(t_music_manager *music_manager);
void UnloadAllAudios(t_music_manager *music_manager);

// Raylib functions
Texture2D LoadTextureFromFile(const char *path);

// Mouse functions
void ChangeSelect(Vector2 mouse_pos, const Button buttons[], int btn_count, int *selected_button);
int MousePressed(Vector2 mouse_pos, const Button buttons[], int btn_count);

// Text functions
int CenterTextPositionX(const char *text, int font_size, int screen_width);
int CenterTextPositionY(int font_size, int screen_height);

// Key functions
const char *CheckKeyName(int key);

// Transition functions
bool AlphaFadingValue(float min, float max, float dt, float factor, float *alpha);

// Weather functions
void InitWeather(t_weather *w);
void UpdateWeather(t_weather *w, float dt);
void DrawWeather(t_weather *w);
void UnloadWeather(t_weather *w);

// Inventory functions (logic)
void InitInventory(t_inventory *inv, int capacity);
t_inv_item *NewInvItem(int id, const char *nom, int prix, int qty);
void AddInvItem(t_inventory *inv, t_inv_item *item);
bool BuyItem(t_inventory *inv, int *money, int id,
			 const char *nom, int prix, int qty);
bool SellItem(t_inventory *inv, int *money, int id, int qty);
void FreeInventory(t_inventory *inv);

// Inventory UI functions
void InitInventoryUI(t_inventory *inv);
void UpdateInventoryUI(t_inventory *inv, Settings *settings);
void DrawInventoryUI(t_inventory *inv);
void UnloadInventoryUI(t_inventory *inv);

// Minimap functions
void InitMinimap(t_minimap *mm, int screen_w, int screen_h);
void UpdateMinimap(t_minimap *mm, float player_x,
				   int screen_w, int screen_h, Settings *settings);
void DrawMinimap(t_minimap *mm, int screen_w, int screen_h);
void UnloadMinimap(t_minimap *mm);

// Secondary mission functions
void InitMissions(t_mission_list *ml);
void CheckMissionProgress(t_mission_list *ml, t_inventory *inv,
						  int *money);
void DrawMissionStatus(t_mission_list *ml, Settings *settings, int vw, int vh);

// Shop panel functions
void InitShopPanel(t_shop_panel *sp);
t_panel_state UpdateShopPanel(t_shop_panel *sp, Settings *settings, t_res res);
void DrawShopPanel(t_shop_panel *sp);
void FreeShopPanel(t_shop_panel *sp);

// Settings UI functions
void InitTheme(Theme *theme);
void DrawButton(Rectangle r, const char *text, bool survol, Theme theme);
void DrawCursor(Rectangle bar, float value, Theme theme);
void InitSettingsUI(t_settings_ui *sui, Settings *settings);
bool UpdateSettingsUI(t_settings_ui *sui, t_res res);
void DrawSettingsUI(t_settings_ui *sui, t_res res);
void UnloadSettingsUI(t_settings_ui *sui);

// Main menu functions
void InitMainMenu(t_main_menu *mm);
void UpdateMainMenu(t_main_menu *mm, float dt, GameState *state, bool *quit, t_res res);
void DrawMainMenu(t_main_menu *mm, Font font, int screen_w, int screen_h);

#endif
