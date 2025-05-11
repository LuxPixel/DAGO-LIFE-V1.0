#include "../includes/header.h" // (A remplacer au fur et à mesure)

int  main(void)
{

    Window_Initialization();
   
    SetTargetFPS(60);

    // Game Loop (if window is not closed)
    Game_Loop();

    // Clear and Close window
    CloseWindow();

    return (0);
}
