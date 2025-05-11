#include "../../includes/header.h" // (A remplacer au fur et à mesure)

void    Game_Loop()
{
    while (!WindowShouldClose())
    {
        // Updating all logics

        BeginDrawing();
        ClearBackground(BLACK);
        DrawFPS(0, 0);
        // State Gear
        State_Check();
        EndDrawing();
    }
}
