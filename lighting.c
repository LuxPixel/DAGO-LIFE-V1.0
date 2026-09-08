#include "raylib.h"

// ----------------------------------------------------------------------------------
// Fonction pour dessiner une lumière cônique / trapézoïdale dans un masque de rendu
// ----------------------------------------------------------------------------------
void DrawConeLight(Rectangle light_src, float coneWidthAtBase, float coneHeight, Color lightColorCore) {
    // Sommets supérieurs (directement sous la source rectangulaire)
    Vector2 topLeft  = { light_src.x, light_src.y + light_src.height };
    Vector2 topRight = { light_src.x + light_src.width, light_src.y + light_src.height };
    
    // Sommets inférieurs (base du cône élargie)
    float centerX = light_src.x + light_src.width / 2.0f;
    Vector2 bottomLeft  = { centerX - coneWidthAtBase / 2.0f, topLeft.y + coneHeight };
    Vector2 bottomRight = { centerX + coneWidthAtBase / 2.0f, topLeft.y + coneHeight };

    // Couleur d'atténuation transparente pour le halo au sol
    Color lightColorFade = (Color){ 0, 0, 0, 0 };

    // Construction du cône à partir de deux triangles pour former le trapèze
    DrawTriangle(topLeft, bottomLeft, bottomRight, lightColorCore);
    DrawTriangle(topLeft, bottomRight, topRight, lightColorCore);

    // Halo adouci à la base du cône (au sol)
    Vector2 baseCenter = { centerX, topLeft.y + coneHeight };
    Color haloColor = (Color){ lightColorCore.r, lightColorCore.g, lightColorCore.b, (unsigned char)(lightColorCore.a / 2) };
    DrawCircleGradient(baseCenter, coneWidthAtBase / 2.0f, haloColor, lightColorFade);
}




















int main(void) {
    InitWindow(1024, 768, "LIGHTING PROTOTYPE");
    ToggleFullscreen();
    
    float dt = GetFrameTime();

    // Définition de deux lampes pour montrer la réutilisabilité
    Rectangle lamp1_src = (Rectangle){ 50 + 20 + 15, GetScreenHeight() - 500, 100, 5 };

    float vehicle_x = 400.0f;

    RenderTexture2D lightMask = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        dt = GetFrameTime();

        if (IsKeyDown(KEY_LEFT)) vehicle_x -= 100 * dt;
        if (IsKeyDown(KEY_RIGHT)) vehicle_x += 100 * dt;

        // 1. MISE À JOUR & RENDU DU MASQUE D'OBSCURITÉ
        BeginTextureMode(lightMask);
            // Obscurité ambiante de la nuit
            ClearBackground((Color){ 10, 10, 20, 230 });

            BeginBlendMode(BLEND_ADDITIVE);

                // Appel de la fonction pour la première lampe
                DrawConeLight(lamp1_src, 350.0f, 450.0f, (Color){ 255, 240, 180, 180 });

            EndBlendMode();
        EndTextureMode();

        // 2. RENDU PRINCIPAL DU JEU / DE LA SCÈNE
        BeginDrawing();
            ClearBackground(BLACK);

            // Décor
            DrawRectangle(0, GetScreenHeight() - 50, GetScreenWidth(), 50, GRAY);
            DrawText("LIGHTING PROTOTYPE", 5, 5, 10, WHITE);

            // Application du masque de nuit
            DrawTextureRec(
                lightMask.texture, 
                (Rectangle){ 0, 0, (float)lightMask.texture.width, (float)-lightMask.texture.height }, 
                (Vector2){ 0, 0 }, 
                WHITE
            );

            // Éléments du décor dessinés APRÈS le masque
            // Lampadaire 1
            DrawRectangle(50, GetScreenHeight() - 500, 20, 500, DARKGRAY);
            DrawRectangle(50, GetScreenHeight() - 520, 150, 20, DARKGRAY);
            DrawRectangleRounded(lamp1_src, 0.8f, 4.0f, RAYWHITE);


            // Voiture 1
            DrawRectangle(vehicle_x, GetScreenHeight() - 175, 100, 100, DARKGRAY);
            DrawRectangle(vehicle_x, GetScreenHeight() - 125, 150, 50, DARKGRAY);
            DrawCircle(vehicle_x + 37.5, GetScreenHeight() - 75, 28.0f, (Color) { 34, 34, 34, 255 });
            DrawCircle(vehicle_x + 112.5, GetScreenHeight() - 75, 28.0f, (Color) { 34, 34, 34, 255 });

            
        EndDrawing();
    }

    UnloadRenderTexture(lightMask);
    CloseWindow();
    return 0;
}