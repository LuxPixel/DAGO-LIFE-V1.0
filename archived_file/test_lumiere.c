#include "raylib.h"

int main(void) {
    // Initialisation
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Raylib 2D Lighing - Exemple");

    // Création de la texture pour le masque de lumière
    RenderTexture2D lightMask = LoadRenderTexture(screenWidth, screenHeight);

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // --- MISE À JOUR ---
        Vector2 mousePos = GetMousePosition();

        // --- DESSIN DU MASQUE DE LUMIÈRE ---
        BeginTextureMode(lightMask);
            // 1. Remplir le masque avec l'obscurité (ex: noir à 90% d'opacité)
            ClearBackground((Color){ 10, 10, 20, 230 });

            // 2. Activer un mode de fusion pour "trouer" le noir
            BeginBlendMode(BLEND_ALPHA);
                
                // Dessiner un cercle de lumière dégradé (blanc au centre, transparent au bord)
                DrawCircleGradient(mousePos.x, mousePos.y, 150, BLANK, WHITE);
                
            EndBlendMode();
        EndTextureMode();

        // --- DESSIN PRINCIPAL ---
        BeginDrawing();
            ClearBackground(RAYWHITE);

            // 1. Dessiner le décor du jeu (Exemple : une grille de rectangles)
            for (int x = 0; x < screenWidth; x += 80) {
                for (int y = 0; y < screenHeight; y += 80) {
                    DrawRectangle(x + 10, y + 10, 60, 60, LIGHTGRAY);
                }
            }
            DrawText("Bougez la souris pour éclairer !", 10, 10, 20, DARKGRAY);

            // 2. Dessiner le masque de lumière par-dessus tout le reste
            // Note : Raylib inverse l'axe Y des RenderTextures, il faut donc utiliser un rectangle source inversé
            DrawTextureRec(
                lightMask.texture, 
                (Rectangle){ 0, 0, (float)lightMask.texture.width, (float)-lightMask.texture.height }, 
                (Vector2){ 0, 0 }, 
                WHITE
            );

        EndDrawing();
    }

    // Libération de la mémoire
    UnloadRenderTexture(lightMask);
    CloseWindow();

    return 0;
}

