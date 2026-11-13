#include "../../includes/dlf.h"

#define MENU_BTN_COUNT  3
#define ANIM_SPEED      8.0f

static const char *LABELS[MENU_BTN_COUNT] = { "JOUER", "OPTIONS", "QUITTER" };

// --- Fullscreen only : sizing proportionnel à la hauteur écran ---
static int BtnW(int sh) { int w = (int)(sh * 0.28f);  if (w < 220) w = 220; if (w > 500) w = 500; return w; }
static int BtnH(int sh) { int h = (int)(sh * 0.055f); if (h < 44)  h = 44;  if (h > 90)  h = 90;  return h; }
static int BtnSpacing(int sh) { int s = (int)(sh * 0.018f); if (s < 12) s = 12; if (s > 32) s = 32; return s; }

void InitMainMenu(MainMenu *mm) {
    mm->selected    = 0;
    mm->title_alpha = 0.0f;
    mm->btn_alpha   = 0.0f;
    for (int i = 0; i < MENU_BTN_COUNT; i++)
        mm->hover_anim[i] = 0.0f;
}

static Rectangle MenuButtonRect(int index, int screen_w, int screen_h) {
    int bw = BtnW(screen_h);
    int bh = BtnH(screen_h);
    int sp = BtnSpacing(screen_h);

    float start_y = screen_h * 0.52f;
    float x = (screen_w - bw) / 2.0f;
    float y = start_y + index * (bh + sp);
    return (Rectangle){x, y, (float)bw, (float)bh};
}

void UpdateMainMenu(MainMenu *mm, float dt, GameState *state, bool *quit) {
    int screen_w = GetScreenWidth();
    int screen_h = GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    if (mm->title_alpha < 1.0f) mm->title_alpha += dt * 1.5f;
    if (mm->title_alpha > 1.0f) mm->title_alpha = 1.0f;
    if (mm->btn_alpha   < 1.0f) mm->btn_alpha   += dt * 1.2f;
    if (mm->btn_alpha   > 1.0f) mm->btn_alpha   = 1.0f;

    if (IsKeyPressed(KEY_DOWN))
        mm->selected = (mm->selected + 1) % MENU_BTN_COUNT;
    if (IsKeyPressed(KEY_UP))
        mm->selected = (mm->selected - 1 + MENU_BTN_COUNT) % MENU_BTN_COUNT;

    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        Rectangle r = MenuButtonRect(i, screen_w, screen_h);
        bool hovered = CheckCollisionPointRec(mouse, r);
        if (hovered) mm->selected = i;
        float target = (i == mm->selected) ? 1.0f : 0.0f;
        mm->hover_anim[i] += (target - mm->hover_anim[i]) * ANIM_SPEED * dt;
    }

    bool confirmed = IsKeyPressed(KEY_ENTER);
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        Rectangle r = MenuButtonRect(i, screen_w, screen_h);
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse, r)) {
            mm->selected = i;
            confirmed = true;
        }
    }

    if (confirmed) {
        switch (mm->selected) {
        case 0: *state = GAME_SCREEN; break;
        case 1: *state = SETTINGS_SCREEN; break;
        case 2: *quit = true; break;
        }
    }
}

void DrawMainMenu(MainMenu *mm, Font font, Screen screen) {
    DrawRectangleGradientV(0, 0, screen.width, screen.height,
        (Color){10, 10, 25, 255}, (Color){20, 10, 40, 255});

    // --- Fullscreen only : tailles proportionnelles ---
    int title_size = (int)(screen.height * 0.09f);
    if (title_size < 44)  title_size = 44;
    if (title_size > 128) title_size = 128;

    int sub_size = (int)(screen.height * 0.025f);
    if (sub_size < 16) sub_size = 16;
    if (sub_size > 36) sub_size = 36;

    int btn_label_size = (int)(BtnH(screen.height) * 0.45f);
    if (btn_label_size < 18) btn_label_size = 18;
    if (btn_label_size > 36) btn_label_size = 36;

    int hint_size = sub_size - 6;
    if (hint_size < 12) hint_size = 12;

    // Trait vertical décoratif
    DrawRectangle(screen.width / 2 - BtnW(screen.height) / 2 - 18, 0, 3, screen.height,
        Fade((Color){200, 0, 50, 255}, 0.25f));

    const char *title    = "DAGO LIFE";
    const char *subtitle = "La vie de Fetra";

    float title_x = (screen.width - MeasureText(title, title_size)) / 2.0f;
    float title_y = screen.height * 0.15f;

    DrawText(title, (int)title_x + 4, (int)title_y + 4, title_size,
        Fade((Color){0, 0, 0, 200}, mm->title_alpha));
    DrawText(title, (int)title_x, (int)title_y, title_size,
        Fade(WHITE, mm->title_alpha));

    float sub_x = (screen.width - MeasureText(subtitle, sub_size)) / 2.0f;
    DrawTextEx(font, subtitle,
        (Vector2){sub_x, title_y + title_size + 8}, sub_size, 1,
        Fade((Color){200, 160, 100, 255}, mm->title_alpha));

    float sep_w = (screen.width < 800) ? screen.width * 0.6f : 260;
    DrawRectangle((screen.width - sep_w) / 2, (int)(title_y + title_size + 38),
        sep_w, 2, Fade((Color){200, 0, 50, 255}, mm->title_alpha));

    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        Rectangle r = MenuButtonRect(i, screen.width, screen.height);
        float h   = mm->hover_anim[i];
        bool  sel = (i == mm->selected);

        DrawRectangleRounded(
            (Rectangle){r.x + 4, r.y + 4, r.width, r.height},
            0.18f, 8, Fade((Color){0, 0, 0, 120}, mm->btn_alpha));

        Color base  = (Color){30, 30, 50, 230};
        Color hover = (Color){200, 0, 50, 255};
        Color body = {
            (unsigned char)(base.r + (hover.r - base.r) * h),
            (unsigned char)(base.g + (hover.g - base.g) * h),
            (unsigned char)(base.b + (hover.b - base.b) * h),
            (unsigned char)(base.a + (hover.a - base.a) * h)
        };
        DrawRectangleRounded(r, 0.18f, 8, Fade(body, mm->btn_alpha));

        if (sel)
            DrawRectangleRoundedLinesEx(r, 0.18f, 8, 2.5f,
                Fade((Color){255, 80, 80, 255}, mm->btn_alpha));

        DrawRectangle((int)r.x + 1, (int)r.y + 10, 3, (int)r.height - 20,
            Fade((Color){255, 80, 80, 255}, h * mm->btn_alpha));

        const char *label = LABELS[i];
        float lx = r.x + (r.width - MeasureText(label, btn_label_size)) / 2.0f;
        float ly = r.y + (r.height - btn_label_size) / 2.0f;
        DrawText(label, (int)lx + 2, (int)ly + 2, btn_label_size,
            Fade((Color){0, 0, 0, 150}, mm->btn_alpha));
        DrawText(label, (int)lx, (int)ly, btn_label_size,
            Fade(sel ? WHITE : (Color){180, 180, 200, 255}, mm->btn_alpha));
    }

    const char *hint = "[HAUT/BAS] Naviguer   [ENTREE] Confirmer";
    float hint_x = (screen.width - MeasureText(hint, hint_size)) / 2.0f;
    DrawText(hint, (int)hint_x, screen.height - 30, hint_size,
        Fade((Color){150, 150, 170, 255}, mm->btn_alpha * 0.8f));

    DrawText("v1.0", screen.width - 50, screen.height - 24, 14,
        Fade((Color){100, 100, 120, 255}, 0.7f));
}