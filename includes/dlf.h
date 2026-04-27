#ifndef DLF_H
#define DLF_H

#include "raylib.h"
#include "dlf_struct.h"
#include "settings.h"
#include "settings_menu.h"
#include "timecycle.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define GAME_TITLE "DAGO LIFE"

#define CONFIG_PATH "assets/data/settings.cfg"
#define DATA_PATH "assets/data/save.dlf"

extern const t_resolution resolutions[3];

// t_player functions
void InitPlayer(t_player *p, int screen_width, int screen_height);
void UpdatePlayer(t_player *p, int screen_width, t_settings settings);
void DrawPlayer(t_player p);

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
void ChangeSelect(Vector2 mouse_pos, const t_button buttons[], int btn_count, int *selected_button);
int MousePressed(Vector2 mouse_pos, const t_button buttons[], int btn_count);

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
void UpdateInventoryUI(t_inventory *inv);
void DrawInventoryUI(t_inventory *inv);
void UnloadInventoryUI(t_inventory *inv);

// Minimap functions
void InitMinimap(t_minimap *mm, int screen_w, int screen_h);
void UpdateMinimap(t_minimap *mm, float player_x,
				   int screen_w, int screen_h);
void DrawMinimap(t_minimap *mm, int screen_w, int screen_h);
void UnloadMinimap(t_minimap *mm);

// Secondary mission functions
void InitMissions(t_mission_list *ml);
void CheckMissionProgress(t_mission_list *ml, t_inventory *inv,
						  int *money);
void DrawMissionStatus(t_mission_list *ml);

// Shop panel functions
void InitShopPanel(t_shop_panel *sp);
t_panel_state UpdateShopPanel(t_shop_panel *sp);
void DrawShopPanel(t_shop_panel *sp);
void FreeShopPanel(t_shop_panel *sp);

#endif
