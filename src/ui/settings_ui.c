#include "../../includes/dlf.h"

void InitTheme(Theme *theme) {
    theme->bg           = (Color){20, 20, 20, 255};
    theme->panel        = (Color){40, 40, 40, 230};
    theme->button       = (Color){200, 0, 0, 255};
    theme->button_hover = (Color){255, 60, 60, 255};
    theme->text         = RAYWHITE;
    theme->accent       = (Color){0, 200, 100, 255};
    theme->shadow       = (Color){0, 0, 0, 80};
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

    // Police proportionnelle à la hauteur du bouton
    int fs = (int)(r.height * 0.42f);
    if (fs < 14) fs = 14;
    if (fs > 28) fs = 28;

    Vector2 text_size = MeasureTextEx(theme.font, text, (float)fs, 1);
    float pos_x = r.x + (r.width - text_size.x) / 2.0f;
    float pos_y = r.y + (r.height - text_size.y) / 2.0f + 1.0f;
    DrawTextEx(theme.font, text, (Vector2){pos_x, pos_y}, (float)fs, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value, Theme theme)
{
    DrawRectangleRounded(bar, 1.0f, 6, (Color){60, 60, 60, 230});
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, Fade(theme.accent, 0.80f));
    float px = bar.x + value * (bar.width - 16);
    DrawCircle(px + 8, bar.y + bar.height / 2, bar.height / 2 + 3, theme.accent);
}

// --- Fullscreen only : layouts proportionnels au panneau ---
// On centralise tous les rectangles de l'UI pour éviter de dupliquer la logique
typedef struct s_settings_layout {
    Rectangle panel;
    Rectangle left_arrow;
    Rectangle resolution_rec;
    Rectangle right_arrow;
    Rectangle bar_volume;
    Rectangle touch_recs[7];
    Rectangle apply_button;
    Rectangle back_button;
    int       font_size_base;
    int       font_size_small;
    int       font_size_title;
} t_settings_layout;

static t_settings_layout ComputeLayout(int width, int height)
{
    t_settings_layout L;

    // Panneau : 76% × 78% centré (comme avant)
    L.panel = (Rectangle){width * 0.12f, height * 0.10f,
                           width * 0.76f, height * 0.78f};

    // Tailles de police proportionnelles à la hauteur du panneau
    L.font_size_title = (int)(L.panel.height * 0.08f);
    if (L.font_size_title < 22) L.font_size_title = 22;
    if (L.font_size_title > 44) L.font_size_title = 44;

    L.font_size_base = (int)(L.panel.height * 0.045f);
    if (L.font_size_base < 16) L.font_size_base = 16;
    if (L.font_size_base > 28) L.font_size_base = 28;

    L.font_size_small = L.font_size_base - 4;
    if (L.font_size_small < 12) L.font_size_small = 12;

    // Offsets proportionnels
    float pad_x      = L.panel.width  * 0.04f;
    float pad_top    = L.panel.height * 0.06f;
    float row_h      = L.panel.height * 0.075f;   // hauteur de ligne
    float field_w    = L.panel.width  * 0.35f;
    float field_h    = row_h * 0.85f;
    float btn_arrow_w = row_h * 1.1f;

    // Ligne "Résolution"
    float res_y = L.panel.y + pad_top + L.panel.height * 0.10f;
    L.left_arrow     = (Rectangle){L.panel.x + pad_x + L.panel.width * 0.22f, res_y, btn_arrow_w, field_h};
    L.resolution_rec = (Rectangle){L.left_arrow.x + L.left_arrow.width + 8, res_y, field_w, field_h};
    L.right_arrow    = (Rectangle){L.resolution_rec.x + L.resolution_rec.width + 8, res_y, btn_arrow_w, field_h};

    // Barre de volume
    L.bar_volume = (Rectangle){L.panel.x + pad_x + L.panel.width * 0.22f,
                                L.panel.y + pad_top + L.panel.height * 0.28f,
                                L.panel.width * 0.45f,
                                row_h * 0.55f};

    // Grille des touches : 2 colonnes × 4 lignes
    float grid_x = L.panel.x + pad_x;
    float grid_y = L.panel.y + pad_top + L.panel.height * 0.38f;
    float col_w  = L.panel.width * 0.45f;
    float line_h = row_h * 1.05f;
    float touch_w = field_w * 0.55f;

    for (int i = 0; i < 7; i++) {
        int col = i % 2;
        int row = i / 2;
        L.touch_recs[i] = (Rectangle){
            grid_x + col * col_w + (col == 0 ? col_w * 0.55f : col_w * 0.45f),
            grid_y + row * line_h,
            touch_w, field_h
        };
    }

    // Boutons bas (Appliquer / Retour)
    float btn_w = L.panel.width * 0.18f;
    float btn_h = L.panel.height * 0.09f;
    if (btn_w < 120) btn_w = 120;
    if (btn_h < 44)  btn_h = 44;

    L.apply_button = (Rectangle){L.panel.x + L.panel.width - btn_w * 2 - 30,
                                  L.panel.y + L.panel.height - btn_h - 20,
                                  btn_w, btn_h};
    L.back_button  = (Rectangle){L.panel.x + L.panel.width - btn_w - 15,
                                  L.panel.y + L.panel.height - btn_h - 20,
                                  btn_w, btn_h};

    return L;
}

void InitSettingsUI(SettingsUI *sui, Settings *settings) {
    InitTheme(&sui->theme);
    sui->settings                = settings;
    sui->is_redefining_left      = false;
    sui->is_redefining_right     = false;
    sui->is_redefining_inventory = false;
    sui->is_redefining_minimap   = false;
    sui->is_redefining_shop      = false;
    sui->is_redefining_mission   = false;
    sui->is_redefining_quit      = false;
    sui->done                    = false;
    sui->applied                 = false;
}

bool UpdateSettingsUI(SettingsUI *sui) {
    int width  = GetScreenWidth();
    int height = GetScreenHeight();
    Vector2 mouse_pos = GetMousePosition();
    t_settings_layout L = ComputeLayout(width, height);

    bool left_sur  = CheckCollisionPointRec(mouse_pos, L.left_arrow);
    bool right_sur = CheckCollisionPointRec(mouse_pos, L.right_arrow);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (left_sur)  sui->settings->resolution_id = (sui->settings->resolution_id + 2) % 3;
        if (right_sur) sui->settings->resolution_id = (sui->settings->resolution_id + 1) % 3;
    }

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) &&
        CheckCollisionPointRec(mouse_pos, L.bar_volume)) {
        float t = (mouse_pos.x - L.bar_volume.x) / L.bar_volume.width;
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        sui->settings->volume = t;
    }

    Rectangle left_touch_rec  = L.touch_recs[0];
    Rectangle right_touch_rec = L.touch_recs[1];
    Rectangle inv_touch_rec   = L.touch_recs[2];
    Rectangle map_touch_rec   = L.touch_recs[3];
    Rectangle shop_touch_rec  = L.touch_recs[4];
    Rectangle miss_touch_rec  = L.touch_recs[5];
    Rectangle quit_touch_rec  = L.touch_recs[6];

    // Capture de touche en cours ?
    if (sui->is_redefining_left || sui->is_redefining_right || sui->is_redefining_inventory ||
        sui->is_redefining_minimap || sui->is_redefining_shop || sui->is_redefining_mission ||
        sui->is_redefining_quit) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            sui->is_redefining_left = sui->is_redefining_right = false;
            sui->is_redefining_inventory = sui->is_redefining_minimap = false;
            sui->is_redefining_shop = sui->is_redefining_mission = sui->is_redefining_quit = false;
        } else {
            int k = GetKeyPressed();
            if (k != 0) {
                if (sui->is_redefining_left)      sui->settings->left_touch    = k;
                if (sui->is_redefining_right)     sui->settings->right_touch   = k;
                if (sui->is_redefining_inventory) sui->settings->key_inventory = k;
                if (sui->is_redefining_minimap)   sui->settings->key_minimap   = k;
                if (sui->is_redefining_shop)      sui->settings->key_shop      = k;
                if (sui->is_redefining_mission)   sui->settings->key_mission   = k;
                if (sui->is_redefining_quit)      sui->settings->key_quit      = k;

                sui->is_redefining_left = sui->is_redefining_right = false;
                sui->is_redefining_inventory = sui->is_redefining_minimap = false;
                sui->is_redefining_shop = sui->is_redefining_mission = sui->is_redefining_quit = false;
            }
        }
        return sui->done;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if      (CheckCollisionPointRec(mouse_pos, L.apply_button)) { SaveSettings(sui->settings); sui->applied = true; sui->done = true; }
        else if (CheckCollisionPointRec(mouse_pos, L.back_button))  { sui->done = true; }
        else if (CheckCollisionPointRec(mouse_pos, left_touch_rec)) sui->is_redefining_left = true;
        else if (CheckCollisionPointRec(mouse_pos, right_touch_rec))sui->is_redefining_right = true;
        else if (CheckCollisionPointRec(mouse_pos, inv_touch_rec))  sui->is_redefining_inventory = true;
        else if (CheckCollisionPointRec(mouse_pos, map_touch_rec))  sui->is_redefining_minimap = true;
        else if (CheckCollisionPointRec(mouse_pos, shop_touch_rec)) sui->is_redefining_shop = true;
        else if (CheckCollisionPointRec(mouse_pos, miss_touch_rec)) sui->is_redefining_mission = true;
        else if (CheckCollisionPointRec(mouse_pos, quit_touch_rec)) sui->is_redefining_quit = true;
    }

    if (IsKeyPressed(KEY_ESCAPE))
        sui->done = true;

    return sui->done;
}

void DrawSettingsUI(SettingsUI *sui) {
    int width  = GetScreenWidth();
    int height = GetScreenHeight();
    Theme theme = sui->theme;
    Settings *s = sui->settings;
    Vector2 mouse_pos = GetMousePosition();
    t_settings_layout L = ComputeLayout(width, height);

    bool left_sur     = CheckCollisionPointRec(mouse_pos, L.left_arrow);
    bool right_sur    = CheckCollisionPointRec(mouse_pos, L.right_arrow);
    bool survol_apply = CheckCollisionPointRec(mouse_pos, L.apply_button);
    bool survol_back  = CheckCollisionPointRec(mouse_pos, L.back_button);

    ClearBackground(theme.bg);
    DrawRectangleRounded(L.panel, 0.02f, 4, Fade(theme.panel, 0.95f));

    // Titre
    DrawTextEx(theme.font, "OPTIONS",
               (Vector2){L.panel.x + 20, L.panel.y + 20},
               (float)L.font_size_title, 1, theme.text);

    // Résolution
    DrawTextEx(theme.font, "Resolution :",
               (Vector2){L.panel.x + L.panel.width * 0.04f, L.left_arrow.y + 4},
               (float)L.font_size_base, 1, theme.text);
    DrawButton(L.left_arrow, "<", left_sur, theme);
    DrawRectangleRounded(L.resolution_rec, 0.08f, 4, Fade((Color){0,0,0,120}, 0.3f));
    const char *res_name = resolutions[s->resolution_id].name;
    Vector2 res_size = MeasureTextEx(theme.font, res_name, (float)L.font_size_base, 1);
    DrawTextEx(theme.font, res_name,
               (Vector2){L.resolution_rec.x + (L.resolution_rec.width - res_size.x) / 2,
                         L.resolution_rec.y + (L.resolution_rec.height - res_size.y) / 2},
               (float)L.font_size_base, 1, theme.text);
    DrawButton(L.right_arrow, ">", right_sur, theme);

    // Volume
    DrawTextEx(theme.font, TextFormat("Volume : %d%%", (int)(s->volume * 100)),
               (Vector2){L.panel.x + L.panel.width * 0.04f, L.bar_volume.y - 4},
               (float)L.font_size_base, 1, theme.text);
    DrawCursor(L.bar_volume, s->volume, theme);

    // Touches
    DrawTextEx(theme.font, "Touches :",
               (Vector2){L.panel.x + L.panel.width * 0.04f, L.touch_recs[0].y - L.font_size_base - 10},
               (float)L.font_size_base, 1, theme.text);

    const char *key_labels[7] = {"Gauche", "Droite", "Inventaire", "Minimap", "Boutique", "Missions", "Quitter"};
    int key_vals[7] = {s->left_touch, s->right_touch, s->key_inventory,
                       s->key_minimap, s->key_shop, s->key_mission, s->key_quit};
    bool is_redef[7] = {sui->is_redefining_left, sui->is_redefining_right,
                        sui->is_redefining_inventory, sui->is_redefining_minimap,
                        sui->is_redefining_shop, sui->is_redefining_mission,
                        sui->is_redefining_quit};

    for (int i = 0; i < 7; i++) {
        Rectangle r = L.touch_recs[i];
        // Label à gauche du champ
        float lx = r.x - MeasureTextEx(theme.font, key_labels[i], (float)L.font_size_base, 1).x - 10;
        float ly = r.y + (r.height - L.font_size_base) / 2;
        DrawTextEx(theme.font, key_labels[i], (Vector2){lx, ly},
                   (float)L.font_size_base, 1, theme.text);

        DrawRectangleRounded(r, 0.08f, 4, Fade(theme.button, is_redef[i] ? 1.0f : 0.6f));
        Vector2 kv = MeasureTextEx(theme.font, CheckKeyName(key_vals[i]),
                                   (float)L.font_size_base, 1);
        DrawTextEx(theme.font, CheckKeyName(key_vals[i]),
                   (Vector2){r.x + (r.width - kv.x) / 2,
                             r.y + (r.height - kv.y) / 2},
                   (float)L.font_size_base, 1, theme.text);

        if (is_redef[i])
            DrawTextEx(theme.font, "Appuyez...",
                       (Vector2){r.x + r.width + 8, r.y + 4},
                       (float)L.font_size_small, 1, theme.text);
    }

    // Boutons bas
    DrawButton(L.apply_button, "APPLIQUER", survol_apply, theme);
    DrawButton(L.back_button,  "RETOUR",    survol_back,  theme);

    DrawTextEx(theme.font, "Dago Life - Options",
               (Vector2){L.panel.x + 20, L.panel.y + L.panel.height - 40},
               (float)L.font_size_small, 1, Fade(theme.text, 0.8f));

    DrawTextEx(theme.font, "[ECHAP] Retour au menu",
               (Vector2){L.panel.x + 20, L.panel.y + L.panel.height - 20},
               (float)L.font_size_small - 2, 1, Fade(theme.text, 0.5f));
}

void UnloadSettingsUI(SettingsUI *sui) {
    UnloadFont(sui->theme.font);
}
