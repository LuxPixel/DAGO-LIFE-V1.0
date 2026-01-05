#include "raylib.h"

Sound   InitThunderSound(void){
    InitAudioDevice();

    Sound   thunder = LoadSound("Bruit_de_Tonnerre.wav");
    return (thunder);
}

void    PlayThunder(Sound thunder){
    PlaySound(thunder);
}

void    UnloadThunderSound(Sound thunder){
    UnloadSound(thunder);
    CloseAudioDevice();
}

void    DrawLightning(int  posi, int  posj, int k)
{
    int     i;
    int     j;
    int     af_i;
    int     af_j;
    int     x;

    i = posi;
    j = posj;
    x = 0;

    while (x < k){
        af_i = i + GetRandomValue(-20, 20);
        af_j = j + 20;

        DrawLine(i, j, af_i, af_j, WHITE);

        i = af_i;
        j = af_j;
        x += 20;
    }
}

int     main(void){
    InitWindow(800, 600, "Creer de Tonnerre");

    SetTargetFPS(60);

    Sound thunder = InitThunderSound();

    int     min, max;
    float time = 0.0f;
    bool    is_light = false;
    bool    is_flash = false;

    min = 2;
    max = 5;
    while (!(WindowShouldClose()))
    {
        time = time + GetFrameTime();

        if (time > GetRandomValue(min, max)){
            time = 0;
            is_light = true;
            is_flash = true;

            if (IsKeyPressed(KEY_SPACE)){
                PlayThunder(thunder);
            }
            //PlayThunder(thunder);

        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (is_flash) is_flash = false;
        if (is_light)
        {
            DrawLightning(400, 0, 400);
            is_light = false;

        }

        EndDrawing();
    }

    UnloadThunderSound(thunder);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}