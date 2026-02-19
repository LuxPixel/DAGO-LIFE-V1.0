#ifndef SETTINGS_H
# define SETTINGS_H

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
} Settings;

void LoadSettings(Settings *settings);
void SaveSettings(Settings *settings);

#endif // !SETTINGS_H

