#ifndef SETTINGS_H
#define SETTINGS_H

#define SETTINGS_FONT_PATH "assets/fonts/Hack-Bold.ttf"

#include "dlf.h"

void LoadSettings(t_settings *settings);
void SaveSettings(t_settings *settings);
void DrawButton(Rectangle r, const char *text, bool survol, t_themes theme);
void DrawCursor(Rectangle bar, float value, t_themes theme);
/*void DrawSettingsMenu(const t_themes *theme,
                      const t_settings *settings,
                      bool is_redefining_left,
                      bool is_redefining_right);
void UpdateSettingsMenu(t_settings *settings,
                        bool *is_redefining_left,
                        bool *is_redefining_right,
                        bool *running);
*/
#endif // !SETTINGS_H
