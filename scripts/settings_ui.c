#include "../includes/settings.h"

const char *resolutions[3] = {"800x600", "1280x720", "1920x1080"};
Font font;
Theme theme;
Settings settings = {0.75f, 1, KEY_A, KEY_D};

void LoadSettings() {
    FILE *f = fopen(CHEMIN_CFG, "r");
    if (!f) return;
    fscanf(f, "volume=%f\nresolution_id=%d\nleft_touch=%d\nright_touch=%d\n",
           &settings.volume, &settings.resolution_id, &settings.left_touch, &settings.right_touch);
    fclose(f);
}

void SaveSettings() {
    FILE *f = fopen(CHEMIN_CFG, "w");
    if (!f) return;
    fprintf(f, "volume=%.3f\nresolution_id=%d\nleft_touch=%d\nright_touch=%d\n",
            settings.volume, settings.resolution_id, settings.left_touch, settings.right_touch);
    fclose(f);
}

void InitTheme() {
    theme.bg = (Color){20, 20, 20, 255};
    theme.panel = (Color){40, 40, 40, 230};
    theme.button = (Color){200, 0, 0, 255};
    theme.button_hover = (Color){255, 60, 60, 255};
    theme.text = RAYWHITE;
    theme.accent = (Color){0, 200, 100, 255};
    theme.shadow = (Color){0,0,0,80};
}

void DrawButton(Rectangle r, const char *text, bool survol) {
    Color c = survol ? theme.button_hover : theme.button;
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height}, 0.15f, 6, theme.shadow);
    DrawRectangleRounded(r, 0.15f, 6, c);

    Vector2 text_size = MeasureTextEx(font, text, 22, 1);
    float posX = r.x + (r.width - text_size.x) / 2.0f;
    float posY = r.y + (r.height - text_size.y) / 2.0f + 1.0f;
    DrawTextEx(font, text, (Vector2){posX, posY}, 22, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value) {
    DrawRectangleRounded(bar, 0.15f, 6, Fade(theme.panel, 0.8f));
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         0.15f, 6, theme.accent);
    float px = bar.x + value * (bar.width - 16);
    DrawCircle(px + 8, bar.y + bar.height/2, bar.height/2 + 3, theme.accent);
}

int main(void) {
    InitWindow(1024, 600, "Dago Life - Paramètres");
    SetTargetFPS(60);

    font = LoadFontEx(CHEMIN_POLICE, 32, 0, 0);
    if (font.baseSize == 0) {
        TraceLog(LOG_WARNING, "Police non trouvée : %s", CHEMIN_POLICE);
        font = GetFontDefault();
    }

    InitTheme();
    LoadSettings();

    bool is_redefining_left = false;
    bool is_redefining_right = false;
    bool running = true;

    while (!WindowShouldClose() && running) {
        BeginDrawing();
        ClearBackground(theme.bg);

        const int width = GetScreenWidth();
        const int height = GetScreenHeight();

        Vector2 mouse_pos = GetMousePosition();
        
        Rectangle panel = {(float)width*0.12f, (float)height*0.10f, (float)width*0.76f, (float)height*0.78f};
        DrawRectangleRounded(panel, 0.02f, 4, Fade(theme.panel, 0.95f));

        DrawTextEx(font, "PARAMÈTRES", (Vector2){panel.x + 20, panel.y + 20}, 40, 1, theme.text);

        // Résolution
        DrawTextEx(font, "Résolution :", (Vector2){panel.x + 40, panel.y + 90}, 22, 1, theme.text);
        Rectangle left_arrow = {panel.x + 220, panel.y + 84, 40, 34};
        Rectangle resolution_rec = {panel.x + 270, panel.y + 84, 260, 34};
        Rectangle right_arrow = {resolution_rec.x + resolution_rec.width + 10, resolution_rec.y, 40, 34};

        bool left_survol = CheckCollisionPointRec(mouse_pos, left_arrow);
        bool right_survol = CheckCollisionPointRec(mouse_pos, right_arrow);
        DrawButton(left_arrow, "<", left_survol);
        DrawRectangleRounded(resolution_rec, 0.08f, 4, Fade((Color){0,0,0,120}, 0.3f));
        DrawTextEx(font, resolutions[settings.resolution_id],
                   (Vector2){resolution_rec.x + 70, resolution_rec.y + 4}, 22, 1, theme.text);
        DrawButton(right_arrow, ">", right_survol);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (left_survol) settings.resolution_id = (settings.resolution_id + 2) % 3;
            if (right_survol) settings.resolution_id = (settings.resolution_id + 1) % 3;
        }

        // Volume
        DrawTextEx(font, TextFormat("Volume : %d%%", (int)(settings.volume*100)),
                   (Vector2){panel.x + 40, panel.y + 150}, 22, 1, theme.text);
        Rectangle bar_volume = {panel.x + 220, panel.y + 150, panel.width*0.45f, 20};
        DrawCursor(bar_volume, settings.volume);
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, bar_volume)) {
            float t = (mouse_pos.x - bar_volume.x) / bar_volume.width;
            if (t < 0) t = 0; if (t > 1) t = 1;
            settings.volume = t;
        }

        // Touche gauche
        DrawTextEx(font, "Touche 'Gauche' :", (Vector2){panel.x + 40, panel.y + 220}, 22, 1, theme.text);
        Rectangle left_touch_rec = {panel.x + 260, panel.y + 216, 200, 34};
        DrawRectangleRounded(left_touch_rec, 0.08f, 4, Fade(theme.button, is_redefining_left ? 1.0f : 0.6f));
        DrawTextEx(font, GetKeyName(settings.left_touch), (Vector2){left_touch_rec.x + 10, left_touch_rec.y + 4}, 22, 1, theme.text);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, left_touch_rec)) is_redefining_left = true;
        if (is_redefining_left) {
            DrawTextEx(font, "Appuyez sur une touche...", (Vector2){left_touch_rec.x + left_touch_rec.width + 5, left_touch_rec.y + 4}, 20, 1, theme.text);
            int k = GetKeyPressed();
            if (k != 0) { settings.left_touch = k; is_redefining_left = false; }
        }

        // Touche droite
        DrawTextEx(font, "Touche 'Droite' :", (Vector2){panel.x + 40, panel.y + 290}, 22, 1, theme.text);
        Rectangle right_touch_rec = {panel.x + 260, panel.y + 290, 200, 34};
        DrawRectangleRounded(right_touch_rec, 0.08f, 4, Fade(theme.button, is_redefining_right ? 1.0f : 0.6f));
        DrawTextEx(font, GetKeyName(settings.right_touch), (Vector2){right_touch_rec.x + 10, right_touch_rec.y + 4}, 22, 1, theme.text);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse_pos, right_touch_rec)) is_redefining_right = true;
        if (is_redefining_right) {
            DrawTextEx(font, "Appuyez sur une touche...", (Vector2){right_touch_rec.x + right_touch_rec.width + 5, right_touch_rec.y + 4}, 20, 1, theme.text);
            int k = GetKeyPressed();
            if (k != 0) { settings.right_touch = k; is_redefining_right = false; }
        }

        // buttons Appliquer / Quitter
        Rectangle apply_button = {panel.x + panel.width - 320, panel.y + panel.height - 80, 140, 50};
        Rectangle quit_button  = {panel.x + panel.width - 160, panel.y + panel.height - 80, 140, 50};
        bool survol_apply = CheckCollisionPointRec(mouse_pos, apply_button);
        bool survol_quit  = CheckCollisionPointRec(mouse_pos, quit_button);
        DrawButton(apply_button, "APPLIQUER", survol_apply);
        DrawButton(quit_button, "QUITTER", survol_quit);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (survol_apply) SaveSettings();
            else if (survol_quit) { SaveSettings(); running = false; }
        }

        DrawTextEx(font, "Dago Life - Paramètres", (Vector2){panel.x + 20, panel.y + panel.height - 40}, 18, 1, Fade(theme.text, 0.8f));

        EndDrawing();
    }

    SaveSettings();
    UnloadFont(font);
    CloseWindow();
    return 0;
}
