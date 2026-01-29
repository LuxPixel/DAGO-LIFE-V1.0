// DagoLife_Brouillard
#include "raylib.h"
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

#define CLOUDS_COUNT 6
#define BULLES_PER_CLOUDS 60
#define COUCHES 2  // nombre de couches pour profondeur

typedef struct {
    Vector2 offset;
    float size;
    float alpha;  // opacité initiale
} Bulle;

typedef struct {
    Vector2 pos;
    float speedX;
    float speedY;
    Bulle bulles[BULLES_PER_CLOUDS];
} cloud;

// Initialisation des bulles
void InitBulles(cloud* n) {
    for(int i=0;i<BULLES_PER_CLOUDS;i++){
        n->bulles[i].offset.x = GetRandomValue(-60,60);
        n->bulles[i].offset.y = GetRandomValue(-40,40);
        n->bulles[i].size = GetRandomValue(15,50);
        n->bulles[i].alpha = ((float)GetRandomValue(3,7))/10.0f;
    }
}

// Initialisation des nuages
void InitNuages(cloud* n, int nb, float vitesseMin, float vitesseMax) {
    for(int i=0;i<nb;i++){
        n[i].pos = (Vector2){ GetRandomValue(0,WIDTH), GetRandomValue(50,HEIGHT/2) };
        n[i].speedX = ((float)GetRandomValue((int)(vitesseMin*100),(int)(vitesseMax*100)))/100.0f;
        n[i].speedY = ((float)GetRandomValue(-1,1))/50.0f;
        InitBulles(&n[i]);
    }
}

// Mise à jour et respiration des nuages
void UpdateNuages(cloud* n, int nb) {
    for(int i=0;i<nb;i++){
        n[i].pos.x += n[i].speedX;
        n[i].pos.y += n[i].speedY;

        // Respiration alpha et légère variation verticale
        for(int j=0;j<BULLES_PER_CLOUDS;j++){
            n[i].bulles[j].alpha += ((float)GetRandomValue(-1,1))/200.0f;
            if(n[i].bulles[j].alpha < 0.2f) n[i].bulles[j].alpha = 0.2f;
            if(n[i].bulles[j].alpha > 0.7f) n[i].bulles[j].alpha = 0.7f;
            n[i].bulles[j].offset.y += ((float)GetRandomValue(-1,1))/20.0f;
        }

        // Rebouclage pour rester dans la fenêtre
        if(n[i].pos.x > WIDTH+60) n[i].pos.x = -60;
        if(n[i].pos.x < -60) n[i].pos.x = WIDTH+60;
        if(n[i].pos.y > HEIGHT/2) n[i].pos.y = HEIGHT/2;
        if(n[i].pos.y < 50) n[i].pos.y = 50;
    }
}

// Dessin des nuages
void DrawNuages(cloud* n, int nb) {
    for(int i=0;i<nb;i++){
        for(int j=0;j<BULLES_PER_CLOUDS;j++){
            Vector2 pos_bulle = { n[i].pos.x + n[i].bulles[j].offset.x,
                                   n[i].pos.y + n[i].bulles[j].offset.y };
            DrawCircleV(pos_bulle, n[i].bulles[j].size, Fade(LIGHTGRAY, n[i].bulles[j].alpha));
        }
    }
}

// Dessin du fond simulé
void DrawFondSimule() {
    DrawRectangle(0,0,WIDTH,HEIGHT/2, SKYBLUE);
    DrawRectangle(0,HEIGHT/2,WIDTH,HEIGHT/2, DARKGREEN);
    DrawTriangle((Vector2){100,300},(Vector2){300,300},(Vector2){200,150}, GRAY);
    DrawTriangle((Vector2){250,300},(Vector2){450,300},(Vector2){350,120}, LIGHTGRAY);
    DrawTriangle((Vector2){400,300},(Vector2){600,300},(Vector2){500,180}, GRAY);
    DrawRectangle(100,HEIGHT/2+50,80,60,BROWN);
    DrawTriangle((Vector2){100,HEIGHT/2+50},(Vector2){180,HEIGHT/2+50},(Vector2){140,HEIGHT/2+20},RED);
    DrawRectangle(300,HEIGHT/2+70,60,50,BROWN);
    DrawTriangle((Vector2){300,HEIGHT/2+70},(Vector2){360,HEIGHT/2+70},(Vector2){330,HEIGHT/2+40},BLUE);
    DrawRectangle(500,HEIGHT/2+60,70,55,BROWN);
    DrawTriangle((Vector2){500,HEIGHT/2+60},(Vector2){570,HEIGHT/2+60},(Vector2){535,HEIGHT/2+30},RED);
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "Dago Life - Brouillard De mada");
    SetTargetFPS(60);

    cloud layer_near[CLOUDS_COUNT];
    cloud layer_far[CLOUDS_COUNT];

    InitNuages(layer_near, CLOUDS_COUNT, 0.1f, 0.3f);   // proche, plus lent
    InitNuages(layer_far, CLOUDS_COUNT, 0.3f, 0.6f);  // lointain, plus rapide

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawFondSimule();

        UpdateNuages(layer_far, CLOUDS_COUNT);
        DrawNuages(layer_far, CLOUDS_COUNT);

        UpdateNuages(layer_near, CLOUDS_COUNT);
        DrawNuages(layer_near, CLOUDS_COUNT);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
