#include "../../includes/dlf.h"

void InitTheme(Theme *theme) {
    theme->bg = (Color){20, 20, 20, 255};
    theme->panel = (Color){40, 40, 40, 230};
    theme->button = (Color){200, 0, 0, 255};
    theme->button_hover = (Color){255, 60, 60, 255};
    theme->text = RAYWHITE;
    theme->accent = (Color){0, 200, 100, 255};
    theme->shadow = (Color){0,0,0,80};
    theme->font = LoadFontEx(SETTINGS_FONT_PATH, 32, 0, 0);
    if (theme->font.baseSize == 0) {
        TraceLog(LOG_WARNING, "Police non trouvée : %s", SETTINGS_FONT_PATH);
        theme->font = GetFontDefault();
    }
}

void DrawButton(Rectangle r, const char *text, bool survol, Theme theme)
{
    Color c = survol ? theme.button_hover : theme.button;
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height}, 0.15f, 6, theme.shadow);
    DrawRectangleRounded(r, 0.15f, 6, c);

    Vector2 text_size = MeasureTextEx(theme.font, text, 22, 1);
    float pos_x = r.x + (r.width - text_size.x) / 2.0f;
    float pos_y = r.y + (r.height - text_size.y) / 2.0f + 1.0f;
    DrawTextEx(theme.font, text, (Vector2){pos_x, pos_y}, 22, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value, Theme theme)
{
    DrawRectangleRounded(bar, 1.0f, 6, (Color){60, 60, 60, 230});
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, Fade(theme.accent, 0.80f));
    float px = bar.x + value * (bar.width - 16);
    DrawCircle(px + 8, bar.y + bar.height/2, bar.height/2 + 3, theme.accent);
}


void InitSettingsUI(t_settings_ui *sui, Settings *settings) {
    InitTheme(&sui->theme);
    sui->settings         = settings;
    sui->is_redefining_left  = false;
    sui->is_redefining_right = false;
    sui->is_redefining_inventory = false;
    sui->is_redefining_minimap = false;
    sui->is_redefining_shop  = false;
    sui->is_redefining_mission = false;
    sui->is_redefining_quit  = false;
    sui->done             = false;
    sui->applied          = false;
}

bool UpdateSettingsUI(t_settings_ui *sui, t_res res) {
    int width  = GetScreenWidth();
    int height = GetScreenHeight();

    Rectangle panel        = {(float)width*0.12f, (float)height*0.10f,
                               (float)width*0.76f, (float)height*0.78f};
    Rectangle left_arrow   = {panel.x + 220, panel.y + 84, 40, 34};
    Rectangle resolution_rec = {panel.x + 270, panel.y + 84, 260, 34};
    Rectangle right_arrow  = {resolution_rec.x + resolution_rec.width + 10,
                               resolution_rec.y, 40, 34};

    bool left_sur  = CheckCollisionPointRec(res.mouse_pos, left_arrow);
    bool right_sur = CheckCollisionPointRec(res.mouse_pos, right_arrow);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (left_sur)  sui->settings->resolution_id = (sui->settings->resolution_id + 2) % 3;
        if (right_sur) sui->settings->resolution_id = (sui->settings->resolution_id + 1) % 3;
    }

    Rectangle bar_volume = {panel.x + 220, panel.y + 220, panel.width*0.45f, 20};
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) &&
        CheckCollisionPointRec(res.mouse_pos, bar_volume)) {
        float t = (res.mouse_pos.x - bar_volume.x) / bar_volume.width;
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        sui->settings->volume = t;
    }

    Rectangle touch_recs[7];
    for(int i=0; i<7; i++) {
        int col = i % 2;
        int row = i / 2;
        touch_recs[i] = (Rectangle){panel.x + 40 + col * 360 + 130, panel.y + 290 + row * 45 - 4, 180, 34};
    }

    Rectangle left_touch_rec  = touch_recs[0];
    Rectangle right_touch_rec = touch_recs[1];
    Rectangle inv_touch_rec   = touch_recs[2];
    Rectangle map_touch_rec   = touch_recs[3];
    Rectangle shop_touch_rec  = touch_recs[4];
    Rectangle miss_touch_rec  = touch_recs[5];
    Rectangle quit_touch_rec  = touch_recs[6];

    Rectangle apply_button = {panel.x + panel.width - 320, panel.y + panel.height - 80, 140, 50};
    Rectangle back_button  = {panel.x + panel.width - 160, panel.y + panel.height - 80, 140, 50};

    if (sui->is_redefining_left || sui->is_redefining_right || sui->is_redefining_inventory ||
        sui->is_redefining_minimap || sui->is_redefining_shop || sui->is_redefining_mission ||
        sui->is_redefining_quit) {
        /* Escape annule la capture sans quitter */
        if (IsKeyPressed(KEY_ESCAPE)) {
            sui->is_redefining_left  = false;
            sui->is_redefining_right = false;
            sui->is_redefining_inventory = false;
            sui->is_redefining_minimap = false;
            sui->is_redefining_shop = false;
            sui->is_redefining_mission = false;
            sui->is_redefining_quit = false;
        } else {
            int k = GetKeyPressed();
            if (k != 0) {
                if (sui->is_redefining_left)      sui->settings->left_touch  = k;
                if (sui->is_redefining_right)     sui->settings->right_touch = k;
                if (sui->is_redefining_inventory) sui->settings->key_inventory = k;
                if (sui->is_redefining_minimap)   sui->settings->key_minimap = k;
                if (sui->is_redefining_shop)      sui->settings->key_shop  = k;
                if (sui->is_redefining_mission)   sui->settings->key_mission = k;
                if (sui->is_redefining_quit)      sui->settings->key_quit = k;

                sui->is_redefining_left  = false;
                sui->is_redefining_right = false;
                sui->is_redefining_inventory = false;
                sui->is_redefining_minimap = false;
                sui->is_redefining_shop = false;
                sui->is_redefining_mission = false;
                sui->is_redefining_quit = false;
            }
        }
        return sui->done;  
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(res.mouse_pos, apply_button)) {
            /* Appliquer : sauvegarder ET redimensionner la fenêtre */
            SaveSettings(sui->settings);

            bool want_fs = sui->settings->is_fullscreen;
            bool is_fs   = IsWindowFullscreen();

            if (want_fs && !is_fs) {
                /* Passer en plein écran */
                int monitor = GetCurrentMonitor();
                int mw = GetMonitorWidth(monitor);
                int mh = GetMonitorHeight(monitor);
                SetWindowSize(mw, mh);
                ToggleFullscreen();
            }
            else if (!want_fs && is_fs) {
                /* Quitter le plein écran  */
                ToggleFullscreen();
                int nw = resolutions[sui->settings->resolution_id].width;
                int nh = resolutions[sui->settings->resolution_id].height;
                SetWindowSize(nw, nh);
            }
            else if (!want_fs && !is_fs) {
                /* Changement de résolution en mode fenêtré normal */
                int nw = resolutions[sui->settings->resolution_id].width;
                int nh = resolutions[sui->settings->resolution_id].height;
                SetWindowSize(nw, nh);
            }
            sui->applied = true;
            sui->done    = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, back_button)) {
            sui->done = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, left_touch_rec)) {
            sui->is_redefining_left = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, right_touch_rec)) {
            sui->is_redefining_right = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, inv_touch_rec)) {
            sui->is_redefining_inventory = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, map_touch_rec)) {
            sui->is_redefining_minimap = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, shop_touch_rec)) {
            sui->is_redefining_shop = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, miss_touch_rec)) {
            sui->is_redefining_mission = true;
        } else if (CheckCollisionPointRec(res.mouse_pos, quit_touch_rec)) {
            sui->is_redefining_quit = true;
        }
        /* Fullscreen toggles */
        if (CheckCollisionPointRec(res.mouse_pos,
            (Rectangle){panel.x + 220, panel.y + 150, 22, 22}))
            sui->settings->is_fullscreen = true;
        if (CheckCollisionPointRec(res.mouse_pos,
            (Rectangle){panel.x + 405, panel.y + 150, 22, 22}))
            sui->settings->is_fullscreen = false;
    }

    /* Escape = retour menu  */
    if (IsKeyPressed(KEY_ESCAPE))
        sui->done = true;

    return sui->done;
}

void DrawSettingsUI(t_settings_ui *sui, t_res res) {
    int width  = GetScreenWidth();
    int height = GetScreenHeight();
    Theme theme = sui->theme;
    Settings *s = sui->settings;

    Rectangle panel        = {(float)width*0.12f, (float)height*0.10f,
                               (float)width*0.76f, (float)height*0.78f};
    Rectangle left_arrow   = {panel.x + 220, panel.y + 84, 40, 34};
    Rectangle resolution_rec = {panel.x + 270, panel.y + 84, 260, 34};
    Rectangle right_arrow  = {resolution_rec.x + resolution_rec.width + 10,
                               resolution_rec.y, 40, 34};
    Rectangle bar_volume   = {panel.x + 220, panel.y + 220, panel.width*0.45f, 20};

    Rectangle apply_button = {panel.x + panel.width - 320, panel.y + panel.height - 80, 140, 50};
    Rectangle back_button  = {panel.x + panel.width - 160, panel.y + panel.height - 80, 140, 50};

    bool left_sur    = CheckCollisionPointRec(res.mouse_pos, left_arrow);
    bool right_sur   = CheckCollisionPointRec(res.mouse_pos, right_arrow);
    bool survol_apply = CheckCollisionPointRec(res.mouse_pos, apply_button);
    bool survol_back  = CheckCollisionPointRec(res.mouse_pos, back_button);

    ClearBackground(theme.bg);
    DrawRectangleRounded(panel, 0.02f, 4, Fade(theme.panel, 0.95f));
    DrawTextEx(theme.font, "OPTIONS", (Vector2){panel.x + 20, panel.y + 20}, 40, 1, theme.text);

    /* Resolution */
    DrawTextEx(theme.font, "Resolution :", (Vector2){panel.x + 40, panel.y + 90}, 22, 1, theme.text);
    DrawButton(left_arrow, "<", left_sur, theme);
    DrawRectangleRounded(resolution_rec, 0.08f, 4, Fade((Color){0,0,0,120}, 0.3f));
    DrawTextEx(theme.font, resolutions[s->resolution_id].name,
               (Vector2){(resolution_rec.x + resolution_rec.width / 2)
                          - MeasureTextEx(theme.font, resolutions[s->resolution_id].name, 22, 1).x / 2,
                resolution_rec.y + 4}, 22, 1, s->is_fullscreen ? GRAY : theme.text);
    DrawButton(right_arrow, ">", right_sur, theme);

    /* Fullscreen / Windowed */
    DrawTextEx(theme.font, "MODE :", (Vector2){panel.x + 40, panel.y + 150}, 22, 1, theme.text);
    DrawRectangle(panel.x + 220, panel.y + 150, 22, 22, WHITE);
    DrawTextEx(theme.font, "FULLSCREEN", (Vector2){panel.x + 250, panel.y + 150}, 22, 1, WHITE);
    DrawRectangle(panel.x + 405, panel.y + 150, 22, 22, WHITE);
    DrawTextEx(theme.font, "WINDOWED",   (Vector2){panel.x + 435, panel.y + 150}, 22, 1, WHITE);
    if (s->is_fullscreen)
        DrawRectangle(panel.x + 224, panel.y + 154, 14, 14, GRAY);
    else
        DrawRectangle(panel.x + 409, panel.y + 154, 14, 14, GRAY);

    /* Volume */
    DrawTextEx(theme.font, TextFormat("Volume : %d%%", (int)(s->volume * 100)),
               (Vector2){panel.x + 40, panel.y + 220}, 22, 1, theme.text);
    DrawCursor(bar_volume, s->volume, theme);


    DrawTextEx(theme.font, "Touches :", (Vector2){panel.x + 40, panel.y + 260}, 22, 1, theme.text);

    const char *key_labels[7] = {"Gauche", "Droite", "Inventaire", "Minimap", "Boutique", "Missions", "Quitter"};
    int key_vals[7] = {s->left_touch, s->right_touch, s->key_inventory, s->key_minimap, s->key_shop, s->key_mission, s->key_quit};
    bool is_redef[7] = {sui->is_redefining_left, sui->is_redefining_right, sui->is_redefining_inventory, sui->is_redefining_minimap, sui->is_redefining_shop, sui->is_redefining_mission, sui->is_redefining_quit};

    for(int i=0; i<7; i++) {
        int col = i % 2;
        int row = i / 2;
        float lx = panel.x + 40 + col * 360;
        float ly = panel.y + 290 + row * 45;
        Rectangle r = {lx + 130, ly - 4, 180, 34};

        DrawTextEx(theme.font, key_labels[i], (Vector2){lx, ly}, 20, 1, theme.text);
        DrawRectangleRounded(r, 0.08f, 4, Fade(theme.button, is_redef[i] ? 1.0f : 0.6f));
        DrawTextEx(theme.font, CheckKeyName(key_vals[i]), (Vector2){r.x + 10, r.y + 4}, 20, 1, theme.text);

        if (is_redef[i])
            DrawTextEx(theme.font, "Appuyez...", (Vector2){r.x + r.width + 5, r.y + 4}, 16, 1, theme.text);
    }

    /* Boutons Appliquer / Retour */
    DrawButton(apply_button, "APPLIQUER", survol_apply, theme);
    DrawButton(back_button,  "RETOUR",    survol_back,  theme);

    DrawTextEx(theme.font, "Dago Life - Options",
               (Vector2){panel.x + 20, panel.y + panel.height - 40},
               18, 1, Fade(theme.text, 0.8f));

    /* Hint Echap */
    DrawTextEx(theme.font, "[ECHAP] Retour au menu",
               (Vector2){panel.x + 20, panel.y + panel.height - 20},
               14, 1, Fade(theme.text, 0.5f));
}

void UnloadSettingsUI(t_settings_ui *sui) {
    UnloadFont(sui->theme.font);
}
