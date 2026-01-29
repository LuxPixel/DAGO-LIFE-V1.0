#include "raylib.h"
#include <math.h>

// Structure pour le fade d'écran
typedef struct {
    float alpha;           // 0.0 (transparent) à 1.0 (opaque)
    int state;             // 0: fade_in, 1: display, 2: fade_out, 3: terminé
    float timer;
    float fadeInTime;
    float displayTime;
    float fadeOutTime;
    bool active;
    Color fadeColor;       // Couleur du fade (généralement BLACK ou WHITE)
} ScreenFade;

// Initialise le fade d'écran
ScreenFade InitScreenFade(float fadeInTime, float displayTime, 
                          float fadeOutTime, Color fadeColor) {
    return (ScreenFade){
        .alpha = 0.0f,
        .state = 0,
        .timer = 0.0f,
        .fadeInTime = fadeInTime,
        .displayTime = displayTime,
        .fadeOutTime = fadeOutTime,
        .active = true,
        .fadeColor = fadeColor
    };
}

// Met à jour le fade d'écran
void UpdateScreenFade(ScreenFade *fade) {
    if (!fade->active) return;
    
    float deltaTime = GetFrameTime() * 1000.0f; // ms
    fade->timer += deltaTime;
    
    switch (fade->state) {
        case 0: // Fade In (écran devient opaque)
            fade->alpha = fade->timer / fade->fadeInTime;
            if (fade->alpha >= 1.0f) {
                fade->alpha = 1.0f;
                fade->timer = 0.0f;
                fade->state = 1;
            }
            break;
            
        case 1: // Display (écran entièrement opaque)
            if (fade->timer >= fade->displayTime) {
                fade->timer = 0.0f;
                fade->state = 2;
            }
            break;
            
        case 2: // Fade Out (écran redevient transparent)
            fade->alpha = 1.0f - (fade->timer / fade->fadeOutTime);
            if (fade->alpha <= 0.0f) {
                fade->alpha = 0.0f;
                fade->timer = 0.0f;
                fade->state = 3;
                fade->active = false;
            }
            break;
    }
}

// Dessine le fade d'écran par-dessus tout
void DrawScreenFade(ScreenFade fade) {
    if (!fade.active || fade.alpha <= 0.0f) return;
    
    Color fadeColor = fade.fadeColor;
    fadeColor.a = (unsigned char)(fade.alpha * 255.0f);
    
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), fadeColor);
}

// Fonction complète qui gère tout
bool DoScreenFade(float fadeInTime, float displayTime, 
                  float fadeOutTime, Color fadeColor) {
    static ScreenFade fade = {0};
    static bool inProgress = false;
    
    // Démarrer une nouvelle animation
    if (!inProgress) {
        fade = InitScreenFade(fadeInTime, displayTime, fadeOutTime, fadeColor);
        inProgress = true;
    }
    
    // Mettre à jour
    UpdateScreenFade(&fade);
    
    // Dessiner
    DrawScreenFade(fade);
    
    // Vérifier si terminé
    if (!fade.active) {
        inProgress = false;
        return true; // Animation terminée
    }
    
    return false; // Animation en cours
}

// Version avec callback pour transition de scène
void ScreenFadeTransition(void (*drawScene)(void), 
                         float fadeInTime, float displayTime,
                         float fadeOutTime, Color fadeColor) {
    static int phase = 0; // 0: fade_out scène actuelle, 1: fade_in nouvelle scène
    static float timer = 0.0f;
    static float alpha = 0.0f;
    
    float deltaTime = GetFrameTime() * 1000.0f;
    
    switch (phase) {
        case 0: // Fade out de la scène actuelle
            timer += deltaTime;
            alpha = timer / fadeOutTime;
            if (alpha > 1.0f) alpha = 1.0f;
            
            // Dessiner la scène avec fade out
            BeginDrawing();
            ClearBackground(RAYWHITE);
            drawScene(); // Dessiner la scène
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), 
                         Fade(fadeColor, alpha));
            EndDrawing();
            
            if (timer >= fadeOutTime) {
                timer = 0.0f;
                phase = 1;
            }
            break;
            
        case 1: // Display (écran noir)
            timer += deltaTime;
            
            BeginDrawing();
            ClearBackground(fadeColor); // Écran entièrement de la couleur de fade
            EndDrawing();
            
            if (timer >= displayTime) {
                timer = 0.0f;
                phase = 2;
            }
            break;
            
        case 2: // Fade in de la nouvelle scène
            timer += deltaTime;
            alpha = 1.0f - (timer / fadeInTime);
            if (alpha < 0.0f) alpha = 0.0f;
            
            // Dessiner la nouvelle scène avec fade in
            BeginDrawing();
            ClearBackground(RAYWHITE);
            drawScene(); // Dessiner la nouvelle scène
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), 
                         Fade(fadeColor, alpha));
            EndDrawing();
            
            if (timer >= fadeInTime) {
                timer = 0.0f;
                phase = 0;
                // Transition terminée
            }
            break;
    }
}

// Exemple d'utilisation dans main()
int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 450;
    
    InitWindow(screenWidth, screenHeight, "Raylib Screen Fade");
    SetTargetFPS(60);
    
    // Charger une texture de fond pour l'exemple
    Texture2D background = LoadTexture("resources/background.png");
    
    // Variables pour l'exemple
    bool fadeTriggered = false;
    int scene = 1; // 1 ou 2 pour alterner
    
    while (!WindowShouldClose()) {
        // Déclencher le fade avec ESPACE
        if (IsKeyPressed(KEY_SPACE)) {
            fadeTriggered = true;
        }
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        // Dessiner le fond
        DrawTexture(background, 0, 0, WHITE);
        
        // Dessiner du contenu selon la scène
        if (scene == 1) {
            DrawText("SCENE 1", 350, 200, 40, BLUE);
            DrawText("Appuyez sur ESPACE pour fade", 250, 300, 20, DARKGRAY);
        } else {
            DrawText("SCENE 2", 350, 200, 40, RED);
            DrawText("Appuyez sur ESPACE pour fade", 250, 300, 20, DARKGRAY);
        }
        
        // Exécuter le fade d'écran si déclenché
        if (fadeTriggered) {
            bool finished = DoScreenFade(1000.0f, 500.0f, 1000.0f, BLACK);
            
            if (finished) {
                fadeTriggered = false;
                // Changer de scène après le fade
                scene = (scene == 1) ? 2 : 1;
            }
        }
        
        // Afficher des informations
        DrawFPS(10, 10);
        DrawText("Fade d'ecran complet", 10, 40, 20, DARKGRAY);
        
        EndDrawing();
    }
    
    UnloadTexture(background);
    CloseWindow();
    
    return 0;
}