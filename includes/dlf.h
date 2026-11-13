#ifndef DLF_H
#define DLF_H

#include "raylib.h"
#include "raymath.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>

#include "constant.h"
#include "dlf_struct.h"
#include "player.h"
#include "npc.h"
#include "camera.h"
#include "timecycle.h"
#include "settings.h"
#include "game_screen.h"
#include "logo_screen.h"
#include "intro.h"
#include "over.h"

extern const Resolution resolutions[3];

// Resources management
void LoadResources(Res *res);
void UnloadResources(Res *res);
void LoadData(Data *data);
void SaveData(Data *data);

// Audio Management
MusicManager *InitAudioManager(const char **files, int nb_files);
void NextMusic(MusicManager *music_manager);
void UnloadAllAudios(MusicManager *music_manager);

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
bool AlphaFadingValueEx(float min, float max, float dt, float factor,
                        t_alpha_fader *fader, float *alpha);   // <-- ajouté

// Weather functions
void InitWeather(Weather *w);
void UpdateWeather(Weather *w, float dt);
void DrawWeather(Weather *w);
void UnloadWeather(Weather *w);

// Inventory functions (logic)
void InitInventory(Inventory *inv, int capacity);
Item *NewInvItem(int id, const char *nom, int prix, int qty);
void AddInvItem(Inventory *inv, Item *item);
bool BuyItem(Inventory *inv, int *money, int id,
             const char *nom, int prix, int qty);
bool SellItem(Inventory *inv, int *money, int id, int qty);
void FreeInventory(Inventory *inv);

// Inventory UI functions
void InitInventoryUI(Inventory *inv);
void UpdateInventoryUI(Inventory *inv, Settings *settings);
void DrawInventoryUI(const Inventory *inv);
void UnloadInventoryUI(Inventory *inv);

// Minimap functions
void InitMinimap(Minimap *mm, int screen_w, int screen_h);
void UpdateMinimap(Minimap *mm, float player_x,
                   int screen_w, int screen_h, Settings *settings);
void DrawMinimap(const Minimap *mm, int screen_w, int screen_h);
void UnloadMinimap(Minimap *mm);

// Secondary mission functions
void InitMissions(MissionList *ml);
void CheckMissionProgress(MissionList *ml, Inventory *inv, int *money);
void UpdateMissionStatus(MissionList *ml, Settings *settings);
void DrawMissionStatus(const MissionList *ml);

// Shop panel functions
void InitShopPanel(ShopPanel *sp);
PanelState UpdateShopPanel(ShopPanel *sp, Settings *settings);
void DrawShopPanel(const ShopPanel *sp);
void FreeShopPanel(ShopPanel *sp);

// Settings UI functions
void InitTheme(Theme *theme);
void DrawButton(Rectangle r, const char *text, bool survol, Theme theme);
void DrawCursor(Rectangle bar, float value, Theme theme);
void InitSettingsUI(SettingsUI *sui, Settings *settings);
bool UpdateSettingsUI(SettingsUI *sui);
void DrawSettingsUI(SettingsUI *sui);
void UnloadSettingsUI(SettingsUI *sui);

// Main menu functions
void InitMainMenu(MainMenu *mm);
void UpdateMainMenu(MainMenu *mm, float dt, GameState *state, bool *quit);
void DrawMainMenu(MainMenu *mm, Font font, Screen screen);

// NPC functions
void InitNPC(NPC *npc, Vector2 pos, Vector2 size, Color color, Rectangle bounds);
void InitNPCManager(NPCManager *manager);
void UpdateNPC(NPC *npc, float dt);
void UpdateNPCManager(NPCManager *manager, float dt);
void DrawNPC(const NPC *npc);
void DrawNPCManager(const NPCManager *manager);

#endif