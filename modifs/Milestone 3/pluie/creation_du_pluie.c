#include "raylib.h"
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 900
#define SCREEN_HEIGHT 600
#define MAX_DROPS 350

typedef struct {
    Vector2 pos;
    float speed;
    float length;
} Rain;

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pluie");
    SetTargetFPS(60);
    srand(time(NULL));

    Rain rain[MAX_DROPS];

    for (int i = 0; i < MAX_DROPS; i++) {
        rain[i].pos.x = rand() % SCREEN_WIDTH;
        rain[i].pos.y = rand() % SCREEN_HEIGHT;
        rain[i].speed = 250 + rand() % 300;
        rain[i].length = 10 + rand() % 15;
    }

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        for (int i = 0; i < MAX_DROPS; i++) {
            rain[i].pos.y += rain[i].speed * dt;

            if (rain[i].pos.y > SCREEN_HEIGHT) {
                rain[i].pos.y = -10;
                rain[i].pos.x = rand() % SCREEN_WIDTH;
            }
        }

        BeginDrawing();
        ClearBackground(SKYBLUE);   

        DrawRectangle(0, SCREEN_HEIGHT - 120, SCREEN_WIDTH, 120, DARKGREEN);

        // pluie
        for (int i = 0; i < MAX_DROPS; i++) {
            DrawLine(
                rain[i].pos.x,
                rain[i].pos.y,
                rain[i].pos.x,
                rain[i].pos.y + rain[i].length,
                BLUE
            );
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}