#include "raylib.h"
#include <stdlib.h>
#include <math.h>

#define MAX_PARTICLES 200

typedef struct {
    Vector2 position;
    Vector2 velocity;
    float size;
    float alpha;
    float wobble;
    bool active;
} Particle;

void DrawParticle(Vector2 pos, float size, float alpha)
{
    DrawCircleV(pos, size, Fade(WHITE, alpha * 0.4f));
    DrawCircleV(pos, size*0.85f, Fade(WHITE, alpha * 0.3f));
    DrawCircleV(pos, size*0.66f, Fade(WHITE, alpha * 0.2f));
    DrawCircleV(pos, size*0.40f, Fade(WHITE, alpha * 0.1f));
}

int main(void)
{
    InitWindow(1400, 900, "fumée");
    SetTargetFPS(50);

    Particle particles[MAX_PARTICLES] = {0};

    while (!WindowShouldClose())
    {
        for (int i = 0; i < MAX_PARTICLES; i++)
        {
            if (!particles[i].active)
            {
                particles[i].active = true;
                particles[i].position = (Vector2){
                    1000 + GetRandomValue(-30,30),
                    600 + GetRandomValue(-5,5)
                };
                particles[i].velocity = (Vector2){
                    GetRandomValue(-5,5)/15.0f,
                    -GetRandomValue(5,15)/15.0f
                };
                particles[i].size = GetRandomValue(6,13);
                particles[i].alpha = GetRandomValue(10,25)/100.0f;
                particles[i].wobble = GetRandomValue(0,260)*DEG2RAD;
                break;
            }
        }

        for (int i = 0; i < MAX_PARTICLES; i++)
        {
            if (particles[i].active)
            {
                particles[i].wobble += 0.05f;
                particles[i].position.x += sinf(particles[i].wobble) * 0.3f;
                particles[i].position.x += particles[i].velocity.x;
                particles[i].position.y += particles[i].velocity.y;

                particles[i].size += 0.015f;
                particles[i].alpha *= 0.992f;

                if (particles[i].alpha <= 0.005f) particles[i].active = false;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        BeginBlendMode(BLEND_ADDITIVE);
        for (int i = 0; i < MAX_PARTICLES; i++)
        {
            if (particles[i].active)
            {
                DrawParticle(particles[i].position, particles[i].size, particles[i].alpha);
            }
        }
        EndBlendMode();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
