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

void DrawButton(Rectangle r, const char *text, bool survol, Theme theme) {
    Color c = survol ? theme.button_hover : theme.button;
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height}, 0.15f, 6, theme.shadow);
    DrawRectangleRounded(r, 0.15f, 6, c);

    Vector2 text_size = MeasureTextEx(theme.font, text, 22, 1);
    float pos_x = r.x + (r.width - text_size.x) / 2.0f;
    float pos_y = r.y + (r.height - text_size.y) / 2.0f + 1.0f;
    DrawTextEx(theme.font, text, (Vector2){pos_x, pos_y}, 22, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value, Theme theme) {
    DrawRectangleRounded(bar, 1.0f, 6, (Color){60, 60, 60, 230});
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, Fade(theme.accent, 0.80f));
    float px = bar.x + value * (bar.width - 16);
    DrawCircle(px + 8, bar.y + bar.height/2, bar.height/2 + 3, theme.accent);
}

int main(void) {
    SetTraceLogLevel(LOG_WARNING);	
    
    Theme       theme;
    Settings    settings;
    const char  *resolutions[3] = {"800x600", "1024x768", "1280x720"};

    InitWindow(1024, 600, "Dago Life - Paramètres");

    InitTheme(&theme);
    LoadSettings(&settings);

    bool is_redefining_left = false;
    bool is_redefining_right = false;
    bool running = true;

    SetExitKey(KEY_NULL);

    SetTargetFPS(60);
    while (!WindowShouldClose() && running) {
        const int width = GetScreenWidth();
        const int height = GetScreenHeight();

        Vector2 mouse_pos = GetMousePosition();
        
        Rectangle panel = {(float)width*0.12f, (float)height*0.10f, (float)width*0.76f, (float)height*0.78f};

        Rectangle left_arrow = {panel.x + 220, panel.y + 84, 40, 34};
        Rectangle resolution_rec = {panel.x + 270, panel.y + 84, 260, 34};
        Rectangle right_arrow = {resolution_rec.x + resolution_rec.width + 10, resolution_rec.y, 40, 34};

        bool left_survol = CheckCollisionPointRec(mouse_pos, left_arrow);
        bool right_survol = CheckCollisionPointRec(mouse_pos, right_arrow);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (left_survol) settings.resolution_id = (settings.resolution_id + 2) % 3;
            if (right_survol) settings.resolution_id = (settings.resolution_id + 1) % 3;
        }

        Rectangle bar_volume = {panel.x + 220, panel.y + 220, panel.width*0.45f, 20};

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, bar_volume)) {
            float t = (mouse_pos.x - bar_volume.x) / bar_volume.width;
            if (t < 0) t = 0;
            if (t > 1) t = 1;
            settings.volume = t;
        }

        Rectangle left_touch_rec = {panel.x + 260, panel.y + 286, 200, 34};
        Rectangle right_touch_rec = {panel.x + 260, panel.y + 336, 200, 34};

        Rectangle apply_button = {panel.x + panel.width - 320, panel.y + panel.height - 80, 140, 50};
        Rectangle quit_button  = {panel.x + panel.width - 160, panel.y + panel.height - 80, 140, 50};
        bool survol_apply = CheckCollisionPointRec(mouse_pos, apply_button);
        bool survol_quit  = CheckCollisionPointRec(mouse_pos, quit_button);

                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (survol_apply) SaveSettings(&settings);
            else if (survol_quit) running = false;
        }

        BeginDrawing();
        ClearBackground(theme.bg);

        DrawRectangleRounded(panel, 0.02f, 4, Fade(theme.panel, 0.95f));

        DrawTextEx(theme.font, "PARAMETRES", (Vector2){panel.x + 20, panel.y + 20}, 40, 1, theme.text);

        // Resolution
        DrawTextEx(theme.font, "Resolution :", (Vector2){panel.x + 40, panel.y + 90}, 22, 1, theme.text);

        DrawButton(left_arrow, "<", left_survol, theme);
        DrawRectangleRounded(resolution_rec, 0.08f, 4, Fade((Color){0,0,0,120}, 0.3f));
        DrawTextEx(theme.font, resolutions[settings.resolution_id],
                   (Vector2){(resolution_rec.x + resolution_rec.width / 2) - MeasureTextEx(theme.font, resolutions[settings.resolution_id], 22, 1).x / 2,
                    resolution_rec.y + 4}, 22, 1, settings.is_fullscreen ? GRAY : theme.text);
        // DrawTextEx(theme.font, resolutions[settings.resolution_id].name,
        //            (Vector2){(resolution_rec.x + resolution_rec.width / 2) - MeasureTextEx(theme.font, resolutions[settings.resolution_id].name, 22, 1).x / 2,
        //             resolution_rec.y + 4}, 22, 1, settings.is_fullscreen ? GRAY : theme.text);
        DrawButton(right_arrow, ">", right_survol, theme);


        // Fullscreen or windowed
        DrawTextEx(theme.font, "MODE :", (Vector2){panel.x + 40, panel.y + 150}, 22, 1, theme.text);

        DrawRectangle(panel.x + 220, panel.y + 150, 22, 22, WHITE);
        DrawTextEx(theme.font, "FULLSCREEN", (Vector2) {panel.x + 250, panel.y + 150}, 22, 1, WHITE);        
        
        DrawRectangle(panel.x + 405, panel.y + 150, 22, 22, WHITE);
        DrawTextEx(theme.font, "WINDOWED", (Vector2) {panel.x + 435, panel.y + 150}, 22, 1, WHITE);

        if (settings.is_fullscreen)
            DrawRectangle(panel.x + 224, panel.y + 154, 14, 14, GRAY);
        else
            DrawRectangle(panel.x + 409, panel.y + 154, 14, 14, GRAY);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)
            && CheckCollisionPointRec(mouse_pos, (Rectangle) {panel.x + 220, panel.y + 150, 22, 22})) settings.is_fullscreen = true;
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)
            && CheckCollisionPointRec(mouse_pos, (Rectangle) {panel.x + 405, panel.y + 150, 22, 22})) settings.is_fullscreen = false;
        
        
        // Volume
        DrawTextEx(theme.font, TextFormat("Volume : %d%%", (int)(settings.volume * 100)),
                   (Vector2){panel.x + 40, panel.y + 220}, 22, 1, theme.text);
        DrawCursor(bar_volume, settings.volume, theme);

        // Touche gauche
        DrawTextEx(theme.font, "Touche 'Gauche' :", (Vector2){panel.x + 40, panel.y + 290}, 22, 1, theme.text);
        DrawRectangleRounded(left_touch_rec, 0.08f, 4, Fade(theme.button, is_redefining_left ? 1.0f : 0.6f));
        DrawTextEx(theme.font, CheckKeyName(settings.left_touch), (Vector2){left_touch_rec.x + 10, left_touch_rec.y + 4}, 22, 1, theme.text);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, left_touch_rec)) is_redefining_left = true;
        if (is_redefining_left) {
            DrawTextEx(theme.font, "Appuyez sur une touche...", (Vector2){left_touch_rec.x + left_touch_rec.width + 5, left_touch_rec.y + 4}, 20, 1, theme.text);
            int k = GetKeyPressed();
            if (k != 0) { settings.left_touch = k; is_redefining_left = false; }
        }

        // Touche droite
        DrawTextEx(theme.font, "Touche 'Droite' :", (Vector2){panel.x + 40, panel.y + 340}, 22, 1, theme.text);
        DrawRectangleRounded(right_touch_rec, 0.08f, 4, Fade(theme.button, is_redefining_right ? 1.0f : 0.6f));
        DrawTextEx(theme.font, CheckKeyName(settings.right_touch), (Vector2){right_touch_rec.x + 10, right_touch_rec.y + 4}, 22, 1, theme.text);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, right_touch_rec)) is_redefining_right = true;
        if (is_redefining_right) {
            DrawTextEx(theme.font, "Appuyez sur une touche...", (Vector2){right_touch_rec.x + right_touch_rec.width + 5, right_touch_rec.y + 4}, 20, 1, theme.text);
            int k = GetKeyPressed();
            if (k != 0) { settings.right_touch = k; is_redefining_right = false; }
        }

        // buttons Appliquer / Quitter
        DrawButton(apply_button, "APPLIQUER", survol_apply, theme);
        DrawButton(quit_button, "QUITTER", survol_quit, theme);

        DrawTextEx(theme.font, "Dago Life - Parametres", (Vector2){panel.x + 20, panel.y + panel.height - 40}, 18, 1, Fade(theme.text, 0.8f));

        EndDrawing();
    }

    UnloadFont(theme.font);
    CloseWindow();
    return (0);
}
