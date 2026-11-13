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
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height},
                         0.15f, 6, theme.shadow);
    DrawRectangleRounded(r, 0.15f, 6, c);

    int fs = (int)(r.height * 0.42f);
    if (fs < 14) fs = 14;
    if (fs > 28) fs = 28;

    Vector2 ts = MeasureTextEx(theme.font, text, (float)fs, 1);
    DrawTextEx(theme.font, text,
               (Vector2){r.x + (r.width - ts.x) / 2.0f,
                         r.y + (r.height - ts.y) / 2.0f + 1.0f},
               (float)fs, 1, theme.text);
}

static void DrawButtonSecondary(Rectangle r, const char *text, bool survol, Theme theme)
{
    Color border = survol ? theme.button_hover : (Color){120, 120, 120, 255};
    Color fill   = survol ? (Color){255, 60, 60, 40} : (Color){0, 0, 0, 40};
    DrawRectangleRounded(r, 0.15f, 6, fill);
    DrawRectangleRoundedLinesEx(r, 0.15f, 6, 2, border);

    int fs = (int)(r.height * 0.42f);
    if (fs < 14) fs = 14;
    if (fs > 28) fs = 28;
    Vector2 ts = MeasureTextEx(theme.font, text, (float)fs, 1);
    DrawTextEx(theme.font, text,
               (Vector2){r.x + (r.width - ts.x) / 2.0f,
                         r.y + (r.height - ts.y) / 2.0f + 1.0f},
               (float)fs, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value, Theme theme)
{
    DrawRectangleRounded(bar, 1.0f, 6, (Color){60, 60, 60, 230});
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, Fade(theme.accent, 0.80f));
    float px = bar.x + value * (bar.width - 16);
    DrawCircle((int)(px + 8), (int)(bar.y + bar.height / 2),
               bar.height / 2 + 3, theme.accent);
}

static void DrawSectionHeader(const char *title, float x, float y, float width,
                              int font_size, Theme theme)
{
    DrawTextEx(theme.font, title, (Vector2){x, y}, (float)font_size, 1,
               (Color){180, 180, 180, 255});
    float label_w = MeasureTextEx(theme.font, title, (float)font_size, 1).x;
    float line_y  = y + font_size / 2.0f;
    float line_x0 = x + label_w + 15;
    float line_x1 = x + width;
    if (line_x1 > line_x0)
        DrawLine((int)line_x0, (int)line_y, (int)line_x1, (int)line_y,
                 (Color){90, 90, 90, 255});
}

static bool DrawCloseButton(Rectangle r, bool survol, Theme theme)
{
    Color c = survol ? theme.button_hover : (Color){150, 150, 150, 255};
    float pad = r.width * 0.28f;
    DrawLineEx((Vector2){r.x + pad, r.y + pad},
               (Vector2){r.x + r.width - pad, r.y + r.height - pad},
               3.0f, c);
    DrawLineEx((Vector2){r.x + r.width - pad, r.y + pad},
               (Vector2){r.x + pad, r.y + r.height - pad},
               3.0f, c);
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
    Rectangle bar_volume;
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

    // Panneau plus compact (il n'y a plus de grille de touches)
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

    // Barre de volume (centrée verticalement)
    float audio_y  = L.panel.y + pad_y + L.font_size_title * 1.6f;
    float volume_y = audio_y + L.font_size_section + 30;
    L.bar_volume = (Rectangle){
        content_x + content_w * 0.35f,
        volume_y,
        content_w * 0.55f,
        L.font_size_base * 1.2f
    };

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

    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) &&
        CheckCollisionPointRec(mouse, L.bar_volume)) {
        float t = (mouse.x - L.bar_volume.x) / L.bar_volume.width;
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        sui->settings->volume = t;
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

    ClearBackground(theme.bg);
    DrawRectangleRounded(L.panel, 0.02f, 4, Fade(theme.panel, 0.95f));
    DrawRectangleRoundedLinesEx(L.panel, 0.02f, 4, 1, (Color){80, 80, 80, 200});

    float pad_x = L.panel.width * 0.06f;
    float content_x = L.panel.x + pad_x;

    // Titre
    DrawTextEx(theme.font, "OPTIONS",
               (Vector2){content_x, L.panel.y + L.panel.height * 0.06f},
               (float)L.font_size_title, 1, theme.text);

    // Croix
    bool close_survol = CheckCollisionPointRec(mouse, L.close_button);
    DrawCloseButton(L.close_button, close_survol, theme);

    // Section AUDIO
    float audio_y = L.panel.y + L.panel.height * 0.06f
                  + L.font_size_title * 1.6f;
    DrawSectionHeader("AUDIO", content_x, audio_y, L.panel.width - pad_x * 2,
                      L.font_size_section, theme);

    // Volume : label + barre + %
    float vol_label_y = L.bar_volume.y + (L.bar_volume.height - L.font_size_base) / 2.0f;
    DrawTextEx(theme.font, "Volume",
               (Vector2){content_x, vol_label_y},
               (float)L.font_size_base, 1, theme.text);

    DrawCursor(L.bar_volume, s->volume, theme);

    const char *pct = TextFormat("%d%%", (int)(s->volume * 100));
    Vector2 pct_size = MeasureTextEx(theme.font, pct, (float)L.font_size_base, 1);
    DrawTextEx(theme.font, pct,
               (Vector2){L.bar_volume.x + L.bar_volume.width + 15,
                         L.bar_volume.y + (L.bar_volume.height - pct_size.y) / 2.0f},
               (float)L.font_size_base, 1, theme.accent);

    // Note : touches configurées dans l'onboarding du jeu
    const char *hint = "Les touches sont apprises pendant le jeu.";
    DrawTextEx(theme.font, hint,
               (Vector2){content_x,
                         L.panel.y + L.panel.height * 0.55f},
               (float)L.font_size_small, 1, Fade(theme.text, 0.5f));

    // Boutons bas
    bool back_survol  = CheckCollisionPointRec(mouse, L.back_button);
    bool apply_survol = CheckCollisionPointRec(mouse, L.apply_button);
    DrawButtonSecondary(L.back_button,  "RETOUR",    back_survol,  theme);
    DrawButton(L.apply_button,          "APPLIQUER", apply_survol, theme);
}

void UnloadSettingsUI(SettingsUI *sui) {
    UnloadFont(sui->theme.font);
}
