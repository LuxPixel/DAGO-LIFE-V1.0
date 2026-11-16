#include "../../includes/dlf.h"
#include <math.h> // Pour sinf() et expf()

#define MENU_BTN_COUNT  3
#define ANIM_SPEED      10.0f

static const char *LABELS[MENU_BTN_COUNT] = { "JOUER", "OPTIONS", "QUITTER" };

// --- Fullscreen only : sizing proportionnel à la hauteur écran ---
static int BtnW(int sh) { int w = (int)(sh * 0.28f);  if (w < 220) w = 220; if (w > 500) w = 500; return w; }
static int BtnH(int sh) { int h = (int)(sh * 0.055f); if (h < 44)  h = 44;  if (h > 90)  h = 90;  return h; }
static int BtnSpacing(int sh) { int s = (int)(sh * 0.018f); if (s < 12) s = 12; if (s > 32) s = 32; return s; }

void InitMainMenu(MainMenu *mm) {
    mm->selected    = 0;
    mm->title_alpha = 0.0f;
    mm->btn_alpha   = 0.0f;
    mm->indicator_y = -1.0f; // -1 indique qu'il n'est pas encore initialisé
    mm->exit_fade   = 0.0f;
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

static Rectangle GetAnimatedButtonRect(MainMenu *mm, int index, int screen_w, int screen_h) {
    Rectangle r = MenuButtonRect(index, screen_w, screen_h);
    float slide_offset = mm->hover_anim[index] * 12.0f;
    r.x += slide_offset;
    return r;
}

void UpdateMainMenu(MainMenu *mm, float dt, GameState *state, bool *quit) {
    int screen_w = GetScreenWidth();
    int screen_h = GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    // --- Animation d'entrée ---
    if (mm->title_alpha < 1.0f) mm->title_alpha += dt * 1.5f;
    if (mm->title_alpha > 1.0f) mm->title_alpha = 1.0f;
    if (mm->btn_alpha   < 1.0f) mm->btn_alpha   += dt * 1.2f;
    if (mm->btn_alpha   > 1.0f) mm->btn_alpha   = 1.0f;

    // --- SI ON EST EN TRAIN DE SORTIR (Le Fade a été lancé) ---
    // On ne lit plus les inputs du joueur, on termine juste la transition.
    if (mm->exit_fade > 0.0f) {
        mm->exit_fade += dt * 3.5f; // Avance le fade
        
        if (mm->exit_fade >= 1.0f) {
            // On change d'écran seulement quand le fade est 100% terminé
            switch (mm->selected) {
                case 0: *state = GAME_SCREEN; break;
                case 1: *state = SETTINGS_SCREEN; break;
                case 2: *quit = true; break;
            }
            mm->exit_fade = 0.0f; // Reset pour la prochaine fois qu'on revient au menu
        }
        return; // On quitte la fonction ici pour ignorer le reste des inputs
    }

    // --- Navigation Clavier ---
    if (IsKeyPressed(KEY_DOWN))
        mm->selected = (mm->selected + 1) % MENU_BTN_COUNT;
    if (IsKeyPressed(KEY_UP))
        mm->selected = (mm->selected - 1 + MENU_BTN_COUNT) % MENU_BTN_COUNT;

    // --- Détection Souris ---
    Vector2 delta = GetMouseDelta();
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        Rectangle r = GetAnimatedButtonRect(mm, i, screen_w, screen_h);
        bool hovered = CheckCollisionPointRec(mouse, r);
        
        if (hovered && (delta.x != 0 || delta.y != 0)) {
            mm->selected = i;
        }
        
        float target = (i == mm->selected) ? 1.0f : 0.0f;
        mm->hover_anim[i] += (target - mm->hover_anim[i]) * (1.0f - expf(-ANIM_SPEED * dt));
    }

    // --- Animation de l'indicateur ---
    Rectangle sel_rect = GetAnimatedButtonRect(mm, mm->selected, screen_w, screen_h);
    float target_indicator_y = sel_rect.y + sel_rect.height * 0.5f;
    
    if (mm->indicator_y < 0.0f) {
        mm->indicator_y = target_indicator_y;
    } else {
        mm->indicator_y += (target_indicator_y - mm->indicator_y) * (1.0f - expf(-15.0f * dt));
    }

    // --- Validation ---
    bool confirmed = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || IsKeyPressed(KEY_SPACE);
    
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        Rectangle r = GetAnimatedButtonRect(mm, i, screen_w, screen_h);
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse, r)) {
            mm->selected = i;
            confirmed = true;
        }
    }

    // --- Déclenchement de la sortie ---
    if (confirmed) {
        mm->exit_fade = 0.001f; // Un epsilon > 0 pour lancer la machine !
    }
}

void DrawMainMenu(MainMenu *mm, Font font, Screen screen) {
    // 1. Fond Beige Sable
    DrawRectangleGradientV(0, 0, screen.width, screen.height, COL_BG_TOP, COL_BG_BOTTOM);

    // 2. Trait vertical décoratif (Rouge)
    DrawRectangle(screen.width / 2 - BtnW(screen.height) / 2 - 30, 0, 4, screen.height,
        Fade(COL_RED, 0.3f * mm->title_alpha));

    // 3. Calcul des tailles
    int title_size = (int)(screen.height * 0.09f);
    if (title_size < 44)  title_size = 44;
    if (title_size > 128) title_size = 128;

    int sub_size = (int)(screen.height * 0.025f);
    if (sub_size < 18) sub_size = 18;
    if (sub_size > 36) sub_size = 36;

    int btn_label_size = (int)(BtnH(screen.height) * 0.45f);
    if (btn_label_size < 18) btn_label_size = 18;
    if (btn_label_size > 36) btn_label_size = 36;

    // 4. Titre
    const char *title    = "DAGO LIFE";
    const char *subtitle = "La vie de Fetra";

    float title_x = (screen.width - MeasureText(title, title_size)) / 2.0f;
    float title_y = screen.height * 0.15f + sinf(GetTime() * 2.0f) * 4.0f;

    DrawText(title, (int)title_x + 5, (int)title_y + 5, title_size, Fade(COL_SHADOW, mm->title_alpha));
    DrawText(title, (int)title_x, (int)title_y, title_size, Fade(COL_WHITE, mm->title_alpha));

    // 5. Sous-titre
    float sub_x = (screen.width - MeasureText(subtitle, sub_size)) / 2.0f;
    DrawTextEx(font, subtitle, (Vector2){sub_x + 2, title_y + title_size + 10}, sub_size, 1, Fade(COL_SHADOW, mm->title_alpha));

    // 6. Séparateur
    float sep_w = (screen.width < 800) ? screen.width * 0.6f : 300;
    DrawRectangle((screen.width - sep_w) / 2, (int)(title_y + title_size + 40),
        sep_w, 4, Fade(COL_GREEN, mm->title_alpha));

    // 7. Boutons
    for (int i = 0; i < MENU_BTN_COUNT; i++) {
        Rectangle draw_r = GetAnimatedButtonRect(mm, i, screen.width, screen.height);
        float h   = mm->hover_anim[i];
        bool  sel = (i == mm->selected);

        // Ombre dure
        DrawRectangleRounded(
            (Rectangle){draw_r.x + 6, draw_r.y + 6, draw_r.width, draw_r.height},
            0.18f, 8, Fade(COL_SHADOW, mm->btn_alpha));

        // Corps du bouton
        Color base  = COL_WHITE;
        Color hover = COL_RED;
        Color body = {
            (unsigned char)(base.r + (hover.r - base.r) * h),
            (unsigned char)(base.g + (hover.g - base.g) * h),
            (unsigned char)(base.b + (hover.b - base.b) * h),
            255
        };
        DrawRectangleRounded(draw_r, 0.18f, 8, Fade(body, mm->btn_alpha));

        // Bordure sélection
        if (sel) {
            DrawRectangleRoundedLinesEx(draw_r, 0.18f, 8, 3.5f, Fade(COL_SHADOW, mm->btn_alpha));
        }

        // Texte du bouton
        const char *label = LABELS[i];
        float lx = draw_r.x + (draw_r.width - MeasureText(label, btn_label_size)) / 2.0f;
        float ly = draw_r.y + (draw_r.height - btn_label_size) / 2.0f;
        
        Color text_col = { 
            (unsigned char)(COL_SHADOW.r + (COL_WHITE.r - COL_SHADOW.r) * h),
            (unsigned char)(COL_SHADOW.g + (COL_WHITE.g - COL_SHADOW.g) * h),
            (unsigned char)(COL_SHADOW.b + (COL_WHITE.b - COL_SHADOW.b) * h),
            255
        };
        
        DrawText(label, (int)lx, (int)ly, btn_label_size, Fade(text_col, mm->btn_alpha));
    }

    // 8. Indicateur
    float ix = GetAnimatedButtonRect(mm, 0, screen.width, screen.height).x - 25;
    DrawTriangle(
        (Vector2){ix,      mm->indicator_y - 10},
        (Vector2){ix,      mm->indicator_y + 10},
        (Vector2){ix + 16, mm->indicator_y},
        Fade(COL_RED, mm->btn_alpha));

    // 9. Fondu de sortie
    if (mm->exit_fade > 0.0f) {
        DrawRectangle(0, 0, screen.width, screen.height, 
            Fade(COL_SHADOW, mm->exit_fade));
    }
}