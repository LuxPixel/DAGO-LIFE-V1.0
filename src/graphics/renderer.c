#include "../../includes/header.h"

int         framesCounter = 0;
const char  *message = "LUX COMPANY";
float       Alpha = 0.0f;
Color       ColorText = RED;
float       FadeSpeed = 0.2f;

void    Draw_Logo()
{
    // Updating opacity...
    // ------------------------------------------------------------------------------------------------------------
    Alpha += FadeSpeed * GetFrameTime();
    if (Alpha >= 1.0f)
        Alpha = 1.0f;
    ColorText.a = (unsigned char)(Alpha * 255);
    unsigned int length = MeasureText(message, 100); // Ceci n'est pas reconnu tant qu'on a pas fait BeginDrawing()
    //-------------------------------------------------------------------------------------------------------------
    // Drawing
    DrawText(TextSubtext(message, 0, framesCounter/30), (GetScreenWidth() / 2) - (length / 2), (GetScreenHeight() / 2) - 50, 100, ColorText);
    framesCounter++;
}

void    Draw_Story()
{
    unsigned int length = MeasureText("HISTOIRE EN COURS DE DEV...", 20);
    DrawText("HISTOIRE EN COURS DE DEV...", (GetScreenWidth() / 2) - (length / 2), (GetScreenHeight() / 2) - 10, 20, RED);
}
