#include "raylib.h"

int main(void)
{
    const int largeur = 1280;
    const int hauteur = 720;

    InitWindow(largeur, hauteur, "Objets 64x64");

    Image imgOeuf = GenImageColor(64, 64, YELLOW);
    ImageDrawCircle(&imgOeuf, 32, 32, 25, WHITE);
    ImageDrawCircle(&imgOeuf, 32, 32, 20, YELLOW);

    Image imgRaisins = GenImageColor(64, 64, PURPLE);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ImageDrawCircle(&imgRaisins, 16 + i*16, 16 + j*16, 6, DARKPURPLE);
        }
    }

    Texture2D textureOeuf = LoadTextureFromImage(imgOeuf);
    Texture2D textureRaisins = LoadTextureFromImage(imgRaisins);

    UnloadImage(imgOeuf);
    UnloadImage(imgRaisins);

    Rectangle positionObjets[] = {
        {200, 200, 64, 64},
        {300, 200, 64, 64}
    };

    Texture2D textures[] = {
        textureOeuf,
        textureRaisins
    };

    char* noms[] = {"Oeuf", "Raisins"};
    int nombreObjets = 2;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("OBJETS DU JEU - 64x64 PIXELS", 200, 100, 32, DARKBLUE);

        for (int i = 0; i < nombreObjets; i++)
        {
            DrawRectangleRec(positionObjets[i], LIGHTGRAY);
            DrawRectangleLinesEx(positionObjets[i], 2, GRAY);
            DrawTexture(textures[i], positionObjets[i].x, positionObjets[i].y, WHITE);
            DrawText(noms[i], positionObjets[i].x, positionObjets[i].y + 70, 22, DARKGRAY);
            DrawText("64x64", positionObjets[i].x, positionObjets[i].y - 25, 16, BLUE);
        }

        DrawText("Tous les objets sont en 64x64 pixels", 200, 350, 24, DARKGREEN);

        EndDrawing();
    }

    UnloadTexture(textureOeuf);
    UnloadTexture(textureRaisins);

    CloseWindow();
    return 0;
}
