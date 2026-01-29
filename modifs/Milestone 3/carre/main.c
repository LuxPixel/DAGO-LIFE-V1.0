#include "raylib.h"

int main(void)
{
    InitWindow(1400, 900, "Rectangle");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(800, 400, 400, 400, BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
