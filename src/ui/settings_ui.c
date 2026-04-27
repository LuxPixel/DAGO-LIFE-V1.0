#include "../../includes/dlf.h"

// void InitTheme(t_themes *theme)
// {
//     theme->bg = (Color){20, 20, 20, 255};
//     theme->panel = (Color){40, 40, 40, 230};
//     theme->button = (Color){200, 0, 0, 255};
//     theme->button_hover = (Color){255, 60, 60, 255};
//     theme->text = RAYWHITE;
//     theme->accent = (Color){0, 200, 100, 255};
//     theme->shadow = (Color){0, 0, 0, 80};
//     theme->font = LoadFontEx(SETTINGS_FONT_PATH, 32, 0, 0);
//     if (theme->font.baseSize == 0)
//     {
//         TraceLog(LOG_WARNING, "Police non trouvée : %s", SETTINGS_FONT_PATH);
//         theme->font = GetFontDefault();
//     }
// }

void DrawButton(Rectangle r, const char *text, bool survol, t_themes theme)
{
    Color c = survol ? theme.button_hover : theme.button;
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height}, 0.15f, 6, theme.shadow);
    DrawRectangleRounded(r, 0.15f, 6, c);

    Vector2 text_size = MeasureTextEx(theme.font, text, 22, 1);
    float pos_x = r.x + (r.width - text_size.x) / 2.0f;
    float pos_y = r.y + (r.height - text_size.y) / 2.0f + 1.0f;
    DrawTextEx(theme.font, text, (Vector2){pos_x, pos_y}, 22, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value, t_themes theme)
{
    DrawRectangleRounded(bar, 1.0f, 6, (Color){60, 60, 60, 230});
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, Fade(theme.accent, 0.80f));
    float px = bar.x + value * (bar.width - 16);
    DrawCircle(px + 8, bar.y + bar.height / 2, bar.height / 2 + 3, theme.accent);
}

// void UpdateSettingsMenu(t_settings *settings,
//                         bool *is_redefining_left,
//                         bool *is_redefining_right,
//                         bool *running)
// {
//     int width = GetScreenWidth();
//     int height = GetScreenHeight();
//     Vector2 mouse_pos = GetMousePosition();

//     // Définition des rectangles (ils peuvent aussi être passés ou recalculés)
//     float panel_x = (float)width * 0.12f;
//     float panel_y = (float)height * 0.10f;
//     float panel_w = (float)width * 0.76f;
//     float panel_h = (float)height * 0.78f;

//     // Résolution : boutons gauche / droite
//     Rectangle left_arrow = {panel_x + 220, panel_y + 84, 40, 34};
//     Rectangle resolution_rec = {panel_x + 270, panel_y + 84, 260, 34};
//     Rectangle right_arrow = {resolution_rec.x + resolution_rec.width + 10, resolution_rec.y, 40, 34};

//     if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
//     {
//         if (CheckCollisionPointRec(mouse_pos, left_arrow))
//             settings->resolution_id = (settings->resolution_id + 2) % 3;
//         if (CheckCollisionPointRec(mouse_pos, right_arrow))
//             settings->resolution_id = (settings->resolution_id + 1) % 3;
//     }

//     // Sélecteur plein écran / fenêtré
//     Rectangle fullscreen_btn = {panel_x + 220, panel_y + 150, 22, 22};
//     Rectangle windowed_btn = {panel_x + 405, panel_y + 150, 22, 22};
//     if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
//     {
//         if (CheckCollisionPointRec(mouse_pos, fullscreen_btn))
//             settings->is_fullscreen = true;
//         if (CheckCollisionPointRec(mouse_pos, windowed_btn))
//             settings->is_fullscreen = false;
//     }

//     // Volume (glissière)
//     float volume_bar_width = panel_w * 0.45f;
//     Rectangle bar_volume = {panel_x + 220, panel_y + 220, volume_bar_width, 20};
//     if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, bar_volume))
//     {
//         float t = (mouse_pos.x - bar_volume.x) / bar_volume.width;
//         if (t < 0)
//             t = 0;
//         if (t > 1)
//             t = 1;
//         settings->volume = t;
//     }

//     // Redéfinition des touches
//     Rectangle left_touch_rec = {panel_x + 260, panel_y + 286, 200, 34};
//     Rectangle right_touch_rec = {panel_x + 260, panel_y + 336, 200, 34};

//     if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, left_touch_rec))
//         *is_redefining_left = true;
//     if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, right_touch_rec))
//         *is_redefining_right = true;

//     if (*is_redefining_left)
//     {
//         int k = GetKeyPressed();
//         if (k != 0)
//         {
//             settings->left_touch = k;
//             *is_redefining_left = false;
//         }
//     }
//     if (*is_redefining_right)
//     {
//         int k = GetKeyPressed();
//         if (k != 0)
//         {
//             settings->right_touch = k;
//             *is_redefining_right = false;
//         }
//     }

//     // Boutons Appliquer / Quitter
//     Rectangle apply_button = {panel_x + panel_w - 320, panel_y + panel_h - 80, 140, 50};
//     Rectangle quit_button = {panel_x + panel_w - 160, panel_y + panel_h - 80, 140, 50};
//     if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
//     {
//         if (CheckCollisionPointRec(mouse_pos, apply_button))
//         {
//             SaveSettings(settings); // sauvegarde
//         }
//         else if (CheckCollisionPointRec(mouse_pos, quit_button))
//         {
//             *running = false;
//         }
//     }
// }

// void DrawSettingsMenu(const t_themes *theme,
//                       const t_settings *settings,
//                       bool is_redefining_left,
//                       bool is_redefining_right)
// {
//     int width = GetScreenWidth();
//     int height = GetScreenHeight();
//     Vector2 mouse_pos = GetMousePosition();

//     float panel_x = (float)width * 0.12f;
//     float panel_y = (float)height * 0.10f;
//     float panel_w = (float)width * 0.76f;
//     float panel_h = (float)height * 0.78f;

//     Rectangle panel = {panel_x, panel_y, panel_w, panel_h};
//     DrawRectangleRounded(panel, 0.02f, 4, Fade(theme->panel, 0.95f));
//     DrawTextEx(theme->font, "PARAMETRES", (Vector2){panel_x + 20, panel_y + 20}, 40, 1, theme->text);

//     // Résolution
//     DrawTextEx(theme->font, "Resolution :", (Vector2){panel_x + 40, panel_y + 90}, 22, 1, theme->text);

//     Rectangle left_arrow = {panel_x + 220, panel_y + 84, 40, 34};
//     Rectangle resolution_rec = {panel_x + 270, panel_y + 84, 260, 34};
//     Rectangle right_arrow = {resolution_rec.x + resolution_rec.width + 10, resolution_rec.y, 40, 34};

//     bool left_survol = CheckCollisionPointRec(mouse_pos, left_arrow);
//     bool right_survol = CheckCollisionPointRec(mouse_pos, right_arrow);

//     DrawButton(left_arrow, "<", left_survol, *theme);
//     DrawRectangleRounded(resolution_rec, 0.08f, 4, Fade((Color){0, 0, 0, 120}, 0.3f));
//     const char *res_name = resolutions[settings->resolution_id].name;
//     float text_width = MeasureTextEx(theme->font, res_name, 22, 1).x;
//     DrawTextEx(theme->font, res_name,
//                (Vector2){resolution_rec.x + resolution_rec.width / 2 - text_width / 2, resolution_rec.y + 4},
//                22, 1, settings->is_fullscreen ? GRAY : theme->text);
//     DrawButton(right_arrow, ">", right_survol, *theme);

//     // Mode plein écran / fenêtré
//     DrawTextEx(theme->font, "MODE :", (Vector2){panel_x + 40, panel_y + 150}, 22, 1, theme->text);
//     DrawRectangle(panel_x + 220, panel_y + 150, 22, 22, WHITE);
//     DrawTextEx(theme->font, "FULLSCREEN", (Vector2){panel_x + 250, panel_y + 150}, 22, 1, WHITE);
//     DrawRectangle(panel_x + 405, panel_y + 150, 22, 22, WHITE);
//     DrawTextEx(theme->font, "WINDOWED", (Vector2){panel_x + 435, panel_y + 150}, 22, 1, WHITE);
//     if (settings->is_fullscreen)
//         DrawRectangle(panel_x + 224, panel_y + 154, 14, 14, GRAY);
//     else
//         DrawRectangle(panel_x + 409, panel_y + 154, 14, 14, GRAY);

//     // Volume
//     DrawTextEx(theme->font, TextFormat("Volume : %d%%", (int)(settings->volume * 100)),
//                (Vector2){panel_x + 40, panel_y + 220}, 22, 1, theme->text);
//     Rectangle bar_volume = {panel_x + 220, panel_y + 220, panel_w * 0.45f, 20};
//     DrawCursor(bar_volume, settings->volume, *theme);

//     // Touche gauche
//     DrawTextEx(theme->font, "Touche 'Gauche' :", (Vector2){panel_x + 40, panel_y + 290}, 22, 1, theme->text);
//     Rectangle left_touch_rec = {panel_x + 260, panel_y + 286, 200, 34};
//     DrawRectangleRounded(left_touch_rec, 0.08f, 4, Fade(theme->button, is_redefining_left ? 1.0f : 0.6f));
//     DrawTextEx(theme->font, CheckKeyName(settings->left_touch),
//                (Vector2){left_touch_rec.x + 10, left_touch_rec.y + 4}, 22, 1, theme->text);
//     if (is_redefining_left)
//         DrawTextEx(theme->font, "Appuyez sur une touche...",
//                    (Vector2){left_touch_rec.x + left_touch_rec.width + 5, left_touch_rec.y + 4}, 20, 1, theme->text);

//     // Touche droite
//     DrawTextEx(theme->font, "Touche 'Droite' :", (Vector2){panel_x + 40, panel_y + 340}, 22, 1, theme->text);
//     Rectangle right_touch_rec = {panel_x + 260, panel_y + 336, 200, 34};
//     DrawRectangleRounded(right_touch_rec, 0.08f, 4, Fade(theme->button, is_redefining_right ? 1.0f : 0.6f));
//     DrawTextEx(theme->font, CheckKeyName(settings->right_touch),
//                (Vector2){right_touch_rec.x + 10, right_touch_rec.y + 4}, 22, 1, theme->text);
//     if (is_redefining_right)
//         DrawTextEx(theme->font, "Appuyez sur une touche...",
//                    (Vector2){right_touch_rec.x + right_touch_rec.width + 5, right_touch_rec.y + 4}, 20, 1, theme->text);

//     // Boutons Appliquer / Quitter
//     Rectangle apply_button = {panel_x + panel_w - 320, panel_y + panel_h - 80, 140, 50};
//     Rectangle quit_button = {panel_x + panel_w - 160, panel_y + panel_h - 80, 140, 50};
//     bool survol_apply = CheckCollisionPointRec(mouse_pos, apply_button);
//     bool survol_quit = CheckCollisionPointRec(mouse_pos, quit_button);
//     DrawButton(apply_button, "APPLIQUER", survol_apply, *theme);
//     DrawButton(quit_button, "QUITTER", survol_quit, *theme);

//     // Pied de page
//     DrawTextEx(theme->font, "Dago Life - Parametres",
//                (Vector2){panel_x + 20, panel_y + panel_h - 40}, 18, 1, Fade(theme->text, 0.8f));
// }
// /*
// int main(void)
// {
//     SetTraceLogLevel(LOG_WARNING);
//     t_theme theme;
//     t_settings settings;
//     InitWindow(1024, 600, "Dago Life - Paramètres");
//     InitTheme(&theme);
//     LoadSettings(&settings);

//     bool is_redefining_left = false;
//     bool is_redefining_right = false;
//     bool running = true;

//     SetExitKey(KEY_NULL);
//     SetTargetFPS(60);

//     while (!WindowShouldClose() && running)
//     {
//         UpdateSettingsMenu(&settings, &is_redefining_left, &is_redefining_right, &running);

//         BeginDrawing();
//         ClearBackground(theme.bg);
//         DrawSettingsMenu(&theme, &settings, is_redefining_left, is_redefining_right);
//         EndDrawing();
//     }

//     UnloadFont(theme.font);
//     CloseWindow();
//     return 0;
// }
// */