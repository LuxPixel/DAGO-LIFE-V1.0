#include "raylib.h"

int main(void)
{
    const int width = 1280;
    const int height = 720;

    InitWindow(width, height, "Objets 64x64");

    Image eggs = GenImageColor(64, 64, YELLOW);
    ImageDrawCircle(&eggs, 32, 32, 25, WHITE);
    ImageDrawCircle(&eggs, 32, 32, 20, YELLOW);

    Image grapes = GenImageColor(64, 64, PURPLE);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ImageDrawCircle(&grapes, 16 + i*16, 16 + j*16, 6, DARKPURPLE);
        }
    }

    Texture2D texture_eggs = LoadTextureFromImage(eggs);
    Texture2D texture_grapes = LoadTextureFromImage(grapes);

    UnloadImage(eggs);
    UnloadImage(grapes);

    Rectangle position_item[] = {
        {200, 200, 64, 64},
        {300, 200, 64, 64}
    };

    Texture2D textures[] = {
        texture_eggs,
        texture_grapes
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
            DrawRectangleRec(position_item[i], LIGHTGRAY);
            DrawRectangleLinesEx(position_item[i], 2, GRAY);
            DrawTexture(textures[i], position_item[i].x, position_item[i].y, WHITE);
            DrawText(noms[i], position_item[i].x, position_item[i].y + 70, 22, DARKGRAY);
            DrawText("64x64", position_item[i].x, position_item[i].y - 25, 16, BLUE);
        }

        DrawText("Tous les objets sont en 64x64 pixels", 200, 350, 24, DARKGREEN);

        EndDrawing();
    }

    UnloadTexture(texture_eggs);
    UnloadTexture(texture_grapes);

    CloseWindow();
    return 0;
}
