#ifndef SETTINGS_H
#define SETTINGS_H

#define SETTINGS_FONT_PATH "assets/fonts/Hack-Bold.ttf"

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
    int     resolution_id;
    bool    is_fullscreen;
    float   volume;
    int     left_touch;
    int     right_touch;
    int     key_inventory;
    int     key_minimap;
    int     key_shop;
    int     key_mission;
    int     key_quit;
} Settings;

void LoadSettings(Settings *settings);
void SaveSettings(Settings *settings);

void DrawButton(Rectangle r, const char *text, bool survol, Theme theme);
void DrawCursor(Rectangle bar, float value, Theme theme);

#endif // !SETTINGS_H
