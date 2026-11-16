#include "../../includes/dlf.h"

void InitTheme(Theme *theme) {
    theme->bg           = COL_BG_BOTTOM;
    theme->panel        = (Color){245, 240, 230, 255}; // Panneau clair
    theme->button       = COL_RED;
    theme->button_hover = (Color){255, 80, 80, 255};   // Rouge plus clair
    theme->text         = COL_SHADOW;
    theme->accent       = COL_GREEN;
    theme->shadow       = COL_SHADOW;
    
    theme->font = LoadFontEx(SETTINGS_FONT_PATH, 32, 0, 0);
    if (theme->font.baseSize == 0) {
        TraceLog(LOG_WARNING, "Police non trouvée : %s", SETTINGS_FONT_PATH);
        theme->font = GetFontDefault();
    }
}

void DrawButton(Rectangle r, const char *text, bool survol, Theme theme)
{
    // Style "Ombre Dure" (Hard Shadow)
    DrawRectangleRounded((Rectangle){r.x + 5, r.y + 5, r.width, r.height},
                         0.15f, 6, Fade(theme.shadow, 0.8f));
                         
    Color c = survol ? theme.button_hover : theme.button;
    DrawRectangleRounded(r, 0.15f, 6, c);

    int fs = (int)(r.height * 0.42f);
    if (fs < 14) fs = 14;
    if (fs > 28) fs = 28;

    Vector2 ts = MeasureTextEx(theme.font, text, (float)fs, 1);
    DrawTextEx(theme.font, text,
               (Vector2){r.x + (r.width - ts.x) / 2.0f,
                         r.y + (r.height - ts.y) / 2.0f},
               (float)fs, 1, COL_WHITE); // Texte blanc sur fond rouge
}

static void DrawButtonSecondary(Rectangle r, const char *text, bool survol, Theme theme)
{
    // Style "Bouton fantôme" avec ombre dure
    DrawRectangleRounded((Rectangle){r.x + 4, r.y + 4, r.width, r.height},
                         0.15f, 6, Fade(theme.shadow, 0.5f));
                         
    Color fill = survol ? (Color){245, 230, 210, 255} : COL_WHITE;
    DrawRectangleRounded(r, 0.15f, 6, fill);
    DrawRectangleRoundedLinesEx(r, 0.15f, 6, 2.5f, survol ? theme.accent : theme.shadow);

    int fs = (int)(r.height * 0.42f);
    if (fs < 14) fs = 14;
    if (fs > 28) fs = 28;
    
    Vector2 ts = MeasureTextEx(theme.font, text, (float)fs, 1);
    DrawTextEx(theme.font, text,
               (Vector2){r.x + (r.width - ts.x) / 2.0f,
                         r.y + (r.height - ts.y) / 2.0f},
               (float)fs, 1, theme.shadow);
}

void DrawCursor(Rectangle bar, float value, Theme theme)
{
    // Fond de la barre (creusé)
    DrawRectangleRounded(bar, 1.0f, 6, (Color){200, 185, 160, 255});
    // Remplissage (Vert tropical)
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, theme.accent);
                         
    // Curseur (Rond rouge avec ombre dure)
    float px = bar.x + value * (bar.width - 16);
    DrawCircle((int)(px + 8) + 2, (int)(bar.y + bar.height / 2) + 2,
               bar.height / 2 + 2, Fade(theme.shadow, 0.5f));
    DrawCircle((int)(px + 8), (int)(bar.y + bar.height / 2),
               bar.height / 2 + 2, COL_RED);
}

static void DrawSectionHeader(const char *title, float x, float y, float width,
                              int font_size, Theme theme)
{
    DrawTextEx(theme.font, title, (Vector2){x, y}, (float)font_size, 1, theme.shadow);
    float label_w = MeasureTextEx(theme.font, title, (float)font_size, 1).x;
    float line_y  = y + font_size / 2.0f;
    float line_x0 = x + label_w + 15;
    float line_x1 = x + width;
    if (line_x1 > line_x0)
        DrawLine((int)line_x0, (int)line_y, (int)line_x1, (int)line_y, theme.shadow);
}

static bool DrawCloseButton(Rectangle r, bool survol, Theme theme)
{
    Color c = survol ? COL_RED : theme.shadow;
    float pad = r.width * 0.28f;
    DrawLineEx((Vector2){r.x + pad, r.y + pad},
               (Vector2){r.x + r.width - pad, r.y + r.height - pad},
               3.5f, c);
    DrawLineEx((Vector2){r.x + r.width - pad, r.y + pad},
               (Vector2){r.x + pad, r.y + r.height - pad},
               3.5f, c);
    if (survol)
        DrawCircleLines((int)(r.x + r.width / 2), (int)(r.y + r.height / 2),
                        r.width * 0.7f, c);
    return IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
           CheckCollisionPointRec(GetMousePosition(), r);
}

// --- Layout ---
typedef struct s_settings_layout {
    Rectangle panel;
    Rectangle close_button;
    Rectangle bar_music;  // NOUVEAU
    Rectangle bar_sfx;    // NOUVEAU
    Rectangle apply_button;
    Rectangle back_button;
    int       font_size_title;
    int       font_size_section;
    int       font_size_base;
    int       font_size_small;
} t_settings_layout;

static t_settings_layout ComputeLayout(int width, int height)
{
    t_settings_layout L;

    L.panel = (Rectangle){width * 0.20f, height * 0.20f,
                           width * 0.60f, height * 0.60f};

    L.font_size_title = (int)(L.panel.height * 0.09f);
    if (L.font_size_title < 22) L.font_size_title = 22;
    if (L.font_size_title > 44) L.font_size_title = 44;

    L.font_size_section = (int)(L.panel.height * 0.05f);
    if (L.font_size_section < 14) L.font_size_section = 14;
    if (L.font_size_section > 22) L.font_size_section = 22;

    L.font_size_base = (int)(L.panel.height * 0.06f);
    if (L.font_size_base < 16) L.font_size_base = 16;
    if (L.font_size_base > 28) L.font_size_base = 28;

    L.font_size_small = L.font_size_base - 4;
    if (L.font_size_small < 12) L.font_size_small = 12;

    float pad_x = L.panel.width * 0.06f;
    float pad_y = L.panel.height * 0.06f;
    float content_x = L.panel.x + pad_x;
    float content_w = L.panel.width - pad_x * 2;

    // Croix
    float close_size = L.font_size_title * 1.2f;
    if (close_size < 28) close_size = 28;
    L.close_button = (Rectangle){
        L.panel.x + L.panel.width - pad_x - close_size,
        L.panel.y + pad_y * 0.6f,
        close_size, close_size
    };

    // Boutons bas
    float btn_h = L.panel.height * 0.12f;
    if (btn_h < 44) btn_h = 44;
    float btn_w = L.panel.width * 0.28f;
    if (btn_w < 130) btn_w = 130;
    float btns_y = L.panel.y + L.panel.height - btn_h - pad_y;

    L.back_button  = (Rectangle){
        L.panel.x + L.panel.width - pad_x - btn_w * 2 - 15,
        btns_y, btn_w, btn_h
    };
    L.apply_button = (Rectangle){
        L.panel.x + L.panel.width - pad_x - btn_w,
        btns_y, btn_w, btn_h
    };

    // Barres Audio (Musique et SFX)
    float audio_y  = L.panel.y + pad_y + L.font_size_title * 1.6f;
    float volume_y = audio_y + L.font_size_section + 20;
    
    float bar_h = L.font_size_base * 0.8f; // Un peu plus fin
    float bar_w = content_w * 0.55f;
    float bar_x = content_x + content_w * 0.35f;

    L.bar_music = (Rectangle){ bar_x, volume_y, bar_w, bar_h };
    L.bar_sfx   = (Rectangle){ bar_x, volume_y + bar_h + 35, bar_w, bar_h }; // Décalé vers le bas

    return L;
}

void InitSettingsUI(SettingsUI *sui, Settings *settings) {
    InitTheme(&sui->theme);
    sui->settings = settings;
    sui->done     = false;
}

bool UpdateSettingsUI(SettingsUI *sui) {
    int width  = GetScreenWidth();
    int height = GetScreenHeight();
    Vector2 mouse = GetMousePosition();
    t_settings_layout L = ComputeLayout(width, height);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(mouse, L.close_button)) { sui->done = true; return true; }
        if (CheckCollisionPointRec(mouse, L.apply_button)) {
            SaveSettings(sui->settings);
            sui->done = true;
            return true;
        }
        if (CheckCollisionPointRec(mouse, L.back_button)) { sui->done = true; return true; }
    }

    // Gestion des deux barres
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        // Musique
        if (CheckCollisionPointRec(mouse, (Rectangle){L.bar_music.x, L.bar_music.y - 10, L.bar_music.width, L.bar_music.height + 20})) {
            float t = (mouse.x - L.bar_music.x) / L.bar_music.width;
            sui->settings->volume_music = (t < 0) ? 0 : (t > 1) ? 1 : t;
        }
        // SFX
        if (CheckCollisionPointRec(mouse, (Rectangle){L.bar_sfx.x, L.bar_sfx.y - 10, L.bar_sfx.width, L.bar_sfx.height + 20})) {
            float t = (mouse.x - L.bar_sfx.x) / L.bar_sfx.width;
            sui->settings->volume_sfx = (t < 0) ? 0 : (t > 1) ? 1 : t;
        }
    }

    if (IsKeyPressed(KEY_ESCAPE)) sui->done = true;
    return sui->done;
}

void DrawSettingsUI(SettingsUI *sui) {
    int width  = GetScreenWidth();
    int height = GetScreenHeight();
    Theme theme = sui->theme;
    Settings *s = sui->settings;
    Vector2 mouse = GetMousePosition();
    t_settings_layout L = ComputeLayout(width, height);

    // 1. Fond dégradé (comme le menu)
    DrawRectangleGradientV(0, 0, width, height, COL_BG_TOP, COL_BG_BOTTOM);

    // 2. Panneau (Ombre dure)
    DrawRectangleRounded((Rectangle){L.panel.x + 6, L.panel.y + 6, L.panel.width, L.panel.height}, 
                         0.02f, 4, Fade(COL_SHADOW, 0.4f));
    DrawRectangleRounded(L.panel, 0.02f, 4, Fade(theme.panel, 1.0f));
    DrawRectangleRoundedLinesEx(L.panel, 0.02f, 4, 2.5f, COL_SHADOW);

    float pad_x = L.panel.width * 0.06f;
    float content_x = L.panel.x + pad_x;

    // Titre
    DrawTextEx(theme.font, "OPTIONS",
               (Vector2){content_x + 2, L.panel.y + L.panel.height * 0.06f + 2},
               (float)L.font_size_title, 1, Fade(COL_SHADOW, 0.3f)); // Ombre
    DrawTextEx(theme.font, "OPTIONS",
               (Vector2){content_x, L.panel.y + L.panel.height * 0.06f},
               (float)L.font_size_title, 1, theme.shadow);

    // Croix
    bool close_survol = CheckCollisionPointRec(mouse, L.close_button);
    DrawCloseButton(L.close_button, close_survol, theme);

    // Section AUDIO
    float audio_y = L.panel.y + L.panel.height * 0.06f + L.font_size_title * 1.6f;
    DrawSectionHeader("AUDIO", content_x, audio_y, L.panel.width - pad_x * 2, L.font_size_section, theme);

    // --- Musique ---
    float music_label_y = L.bar_music.y + (L.bar_music.height - L.font_size_base) / 2.0f;
    DrawTextEx(theme.font, "Musique", (Vector2){content_x, music_label_y}, (float)L.font_size_base, 1, theme.text);
    DrawCursor(L.bar_music, s->volume_music, theme);

    // --- SFX ---
    float sfx_label_y = L.bar_sfx.y + (L.bar_sfx.height - L.font_size_base) / 2.0f;
    DrawTextEx(theme.font, "Effets Sonores", (Vector2){content_x, sfx_label_y}, (float)L.font_size_base, 1, theme.text);
    DrawCursor(L.bar_sfx, s->volume_sfx, theme);


    // Boutons bas
    bool back_survol  = CheckCollisionPointRec(mouse, L.back_button);
    bool apply_survol = CheckCollisionPointRec(mouse, L.apply_button);
    DrawButtonSecondary(L.back_button,  "RETOUR",    back_survol,  theme);
    DrawButton(L.apply_button,          "APPLIQUER", apply_survol, theme);
}

void UnloadSettingsUI(SettingsUI *sui) {
    if (sui->theme.font.texture.id != GetFontDefault().texture.id) {
        UnloadFont(sui->theme.font);
    }
}
