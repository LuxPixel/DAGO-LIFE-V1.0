// paramètres_ui.c
// Compilation : gcc src/parametres_ui.c -o bin/parametres -lraylib -lm -lpthread -ldl
// Exécution : ./bin/parametres

#include "raylib.h"
#include <stdio.h>
#include <string.h>

#define CHEMIN_POLICE "assets/fonts/Montserrat-Bold.ttf"
#define CHEMIN_CFG    "parametres.cfg"

typedef struct {
    Color fond;
    Color panneau;
    Color bouton;
    Color boutonSurvol;
    Color texte;
    Color accent;
    Color ombre; // sans accent
} Theme;

typedef struct {
    float volume;
    int resolutionIndex;
    int toucheGauche;
} Parametres;

const char *resolutions[] = {"800x600", "1280x720", "1920x1080"};
const int NB_RESOLUTIONS = 3;
Font police;
Theme theme;
Parametres parametres = {0.75f, 1, KEY_A};

bool PointDansRectangle(Vector2 p, Rectangle r) {
    return (p.x >= r.x && p.x <= r.x + r.width && p.y >= r.y && p.y <= r.y + r.height);
}

void ChargerParametres() {
    FILE *f = fopen(CHEMIN_CFG, "r");
    if (!f) return;
    fscanf(f, "volume=%f\nresolution=%d\ntoucheGauche=%d\n",
           &parametres.volume, &parametres.resolutionIndex, &parametres.toucheGauche);
    fclose(f);
}

void SauvegarderParametres() {
    FILE *f = fopen(CHEMIN_CFG, "w");
    if (!f) return;
    fprintf(f, "volume=%.3f\nresolution=%d\ntoucheGauche=%d\n",
            parametres.volume, parametres.resolutionIndex, parametres.toucheGauche);
    fclose(f);
}

void InitialiserTheme() {
    theme.fond = (Color){20, 20, 20, 255};
    theme.panneau = (Color){40, 40, 40, 230};
    theme.bouton = (Color){200, 0, 0, 255};
    theme.boutonSurvol = (Color){255, 60, 60, 255};
    theme.texte = RAYWHITE;
    theme.accent = (Color){0, 200, 100, 255};
    theme.ombre = (Color){0,0,0,80};
}

void DessinerBouton(Rectangle r, const char *texte, bool survol) {
    Color c = survol ? theme.boutonSurvol : theme.bouton;
    DrawRectangleRounded(r, 0.15f, 6, c);
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height}, 0.15f, 6, theme.ombre);

    Vector2 tailleTexte = MeasureTextEx(police, texte, 22, 1);
    float posX = r.x + (r.width - tailleTexte.x) / 2.0f;
    float posY = r.y + (r.height - tailleTexte.y) / 2.0f + 1.0f;
    DrawTextEx(police, texte, (Vector2){posX, posY}, 22, 1, theme.texte);
}

void DessinerCurseur(Rectangle barre, float valeur) {
    DrawRectangleRounded(barre, 0.15f, 6, Fade(theme.panneau, 0.8f));
    DrawRectangleRounded((Rectangle){barre.x, barre.y, barre.width * valeur, barre.height},
                         0.15f, 6, theme.accent);
    float px = barre.x + valeur * (barre.width - 16);
    DrawCircle(px + 8, barre.y + barre.height/2, barre.height/2 + 3, theme.accent);
}

int main(void) {
    InitWindow(1280, 720, "Dago Life - Paramètres");
    SetTargetFPS(60);

    police = LoadFontEx(CHEMIN_POLICE, 32, 0, 0);
    if (police.baseSize == 0) {
        TraceLog(LOG_WARNING, "Police non trouvée : %s", CHEMIN_POLICE);
        police = GetFontDefault();
    }

    InitialiserTheme();
    ChargerParametres();

    bool redefTouche = false;
    bool enCours = true;

    while (!WindowShouldClose() && enCours) {
        BeginDrawing();
        ClearBackground(theme.fond);

        int L = GetScreenWidth(), H = GetScreenHeight();
        Rectangle panneau = {(float)L*0.12f, (float)H*0.10f, (float)L*0.76f, (float)H*0.78f};
        DrawRectangleRounded(panneau, 0.02f, 4, Fade(theme.panneau, 0.95f));

        DrawTextEx(police, "PARAMÈTRES", (Vector2){panneau.x + 20, panneau.y + 20}, 40, 1, theme.texte);

        // Volume
        DrawTextEx(police, TextFormat("Volume : %d%%", (int)(parametres.volume*100)),
                   (Vector2){panneau.x + 40, panneau.y + 90}, 22, 1, theme.texte);
        Rectangle barreVolume = {panneau.x + 220, panneau.y + 86, panneau.width*0.45f, 20};
        DessinerCurseur(barreVolume, parametres.volume);
        Vector2 souris = GetMousePosition();
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && PointDansRectangle(souris, barreVolume)) {
            float t = (souris.x - barreVolume.x) / barreVolume.width;
            if (t < 0) t = 0; if (t > 1) t = 1;
            parametres.volume = t;
        }

        // Résolution
        DrawTextEx(police, "Résolution :", (Vector2){panneau.x + 40, panneau.y + 150}, 22, 1, theme.texte);
        Rectangle flecheG = {panneau.x + 220, panneau.y + 140, 40, 34};
        Rectangle boiteRes = {panneau.x + 270, panneau.y + 140, 260, 34};
        Rectangle flecheD = {boiteRes.x + boiteRes.width + 10, boiteRes.y, 40, 34};

        bool survolG = PointDansRectangle(souris, flecheG);
        bool survolD = PointDansRectangle(souris, flecheD);
        DessinerBouton(flecheG, "<", survolG);
        DrawRectangleRounded(boiteRes, 0.08f, 4, Fade((Color){0,0,0,120}, 0.3f));
        DrawTextEx(police, resolutions[parametres.resolutionIndex],
                   (Vector2){boiteRes.x + 70, boiteRes.y + 4}, 22, 1, theme.texte);
        DessinerBouton(flecheD, ">", survolD);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (survolG) parametres.resolutionIndex = (parametres.resolutionIndex - 1 + NB_RESOLUTIONS) % NB_RESOLUTIONS;
            if (survolD) parametres.resolutionIndex = (parametres.resolutionIndex + 1) % NB_RESOLUTIONS;
        }

        // Touche gauche
        DrawTextEx(police, "Touche 'Gauche' :", (Vector2){panneau.x + 40, panneau.y + 220}, 22, 1, theme.texte);
        Rectangle boiteTouche = {panneau.x + 260, panneau.y + 216, 200, 34};
        DrawRectangleRounded(boiteTouche, 0.08f, 4, Fade(theme.bouton, redefTouche ? 1.0f : 0.6f));
        const char *nomTouche = GetKeyName(parametres.toucheGauche);
        DrawTextEx(police, nomTouche, (Vector2){boiteTouche.x + 10, boiteTouche.y + 4}, 22, 1, theme.texte);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && PointDansRectangle(souris, boiteTouche)) redefTouche = true;
        if (redefTouche) {
            DrawTextEx(police, "Appuyez sur une touche...", (Vector2){boiteTouche.x + 480, boiteTouche.y + 4}, 20, 1, theme.texte);
            int k = GetKeyPressed();
            if (k != 0) { parametres.toucheGauche = k; redefTouche = false; }
        }

        // Boutons Appliquer / Quitter
        Rectangle btnAppliquer = {panneau.x + panneau.width - 320, panneau.y + panneau.height - 80, 140, 50};
        Rectangle btnQuitter  = {panneau.x + panneau.width - 160, panneau.y + panneau.height - 80, 140, 50};
        bool survolAppliquer = PointDansRectangle(souris, btnAppliquer);
        bool survolQuitter  = PointDansRectangle(souris, btnQuitter);
        DessinerBouton(btnAppliquer, "APPLIQUER", survolAppliquer);
        DessinerBouton(btnQuitter, "QUITTER", survolQuitter);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (survolAppliquer) SauvegarderParametres();
            else if (survolQuitter) { SauvegarderParametres(); enCours = false; }
        }

        DrawTextEx(police, "Dago Life - Paramètres", (Vector2){panneau.x + 20, panneau.y + panneau.height - 40}, 18, 1, Fade(theme.texte, 0.8f));

        EndDrawing();
    }

    SauvegarderParametres();
    UnloadFont(police);
    CloseWindow();
    return 0;
}
