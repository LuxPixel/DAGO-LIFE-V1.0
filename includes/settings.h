#ifndef SETTINGS_H
#define SETTINGS_H

#define SETTINGS_FONT_PATH "assets/fonts/Hack-Bold.ttf"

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

void LoadSettings(t_settings *settings);
void SaveSettings(t_settings *settings);

void DrawSettingsMenu(const t_theme *theme,
                      const t_settings *settings,
                      bool is_redefining_left,
                      bool is_redefining_right);
void UpdateSettingsMenu(t_settings *settings,
                        bool *is_redefining_left,
                        bool *is_redefining_right,
                        bool *running);

#endif // !SETTINGS_H
