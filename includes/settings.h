#ifndef SETTINGS_H
#define SETTINGS_H

// Touches par défaut (constantes, non configurables)
#define DEFAULT_KEY_LEFT      KEY_LEFT
#define DEFAULT_KEY_RIGHT     KEY_RIGHT
#define DEFAULT_KEY_INVENTORY KEY_I
#define DEFAULT_KEY_MINIMAP   KEY_M
#define DEFAULT_KEY_SHOP      KEY_B
#define DEFAULT_KEY_MISSION   KEY_J
#define DEFAULT_KEY_QUIT      KEY_ESCAPE

typedef struct {
    Color bg;
    Color panel;
    Color button;
    Color button_hover;
    Color text;
    Color accent;
    Color shadow;
    Font  font;
} Theme;

typedef struct {
    float volume_music;
    float volume_sfx;
} Settings;

void LoadSettings(Settings *settings);
void SaveSettings(Settings *settings);

void DrawButton(Rectangle r, const char *text, bool survol, Theme theme);
void DrawCursor(Rectangle bar, float value, Theme theme);

#endif