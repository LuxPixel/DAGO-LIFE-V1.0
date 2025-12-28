// DagoLife_Brouillard
#include "raylib.h"
#include <stdlib.h>

#define LARGEUR 800
#define HAUTEUR 600

#define NB_NUAGES 6
#define BULLES_PAR_NUAGE 60
#define COUCHES 2  // nombre de couches pour profondeur

typedef struct {
    Vector2 offset;
    float taille;
    float alpha;  // opacité initiale
} Bulle;

typedef struct {
    Vector2 pos;
    float vitesseX;
    float vitesseY;
    Bulle bulles[BULLES_PAR_NUAGE];
} Nuage;

// Initialisation des bulles
void InitBulles(Nuage* n) {
    for(int i=0;i<BULLES_PAR_NUAGE;i++){
        n->bulles[i].offset.x = GetRandomValue(-60,60);
        n->bulles[i].offset.y = GetRandomValue(-40,40);
        n->bulles[i].taille = GetRandomValue(15,50);
        n->bulles[i].alpha = ((float)GetRandomValue(3,7))/10.0f;
    }
}

// Initialisation des nuages
void InitNuages(Nuage* n, int nb, float vitesseMin, float vitesseMax) {
    for(int i=0;i<nb;i++){
        n[i].pos = (Vector2){ GetRandomValue(0,LARGEUR), GetRandomValue(50,HAUTEUR/2) };
        n[i].vitesseX = ((float)GetRandomValue((int)(vitesseMin*100),(int)(vitesseMax*100)))/100.0f;
        n[i].vitesseY = ((float)GetRandomValue(-1,1))/50.0f;
        InitBulles(&n[i]);
    }
}

// Mise à jour et respiration des nuages
void UpdateNuages(Nuage* n, int nb) {
    for(int i=0;i<nb;i++){
        n[i].pos.x += n[i].vitesseX;
        n[i].pos.y += n[i].vitesseY;

        // Respiration alpha et légère variation verticale
        for(int j=0;j<BULLES_PAR_NUAGE;j++){
            n[i].bulles[j].alpha += ((float)GetRandomValue(-1,1))/200.0f;
            if(n[i].bulles[j].alpha < 0.2f) n[i].bulles[j].alpha = 0.2f;
            if(n[i].bulles[j].alpha > 0.7f) n[i].bulles[j].alpha = 0.7f;
            n[i].bulles[j].offset.y += ((float)GetRandomValue(-1,1))/20.0f;
        }

        // Rebouclage pour rester dans la fenêtre
        if(n[i].pos.x > LARGEUR+60) n[i].pos.x = -60;
        if(n[i].pos.x < -60) n[i].pos.x = LARGEUR+60;
        if(n[i].pos.y > HAUTEUR/2) n[i].pos.y = HAUTEUR/2;
        if(n[i].pos.y < 50) n[i].pos.y = 50;
    }
}

// Dessin des nuages
void DrawNuages(Nuage* n, int nb) {
    for(int i=0;i<nb;i++){
        for(int j=0;j<BULLES_PAR_NUAGE;j++){
            Vector2 pos_bulle = { n[i].pos.x + n[i].bulles[j].offset.x,
                                   n[i].pos.y + n[i].bulles[j].offset.y };
            DrawCircleV(pos_bulle, n[i].bulles[j].taille, Fade(LIGHTGRAY, n[i].bulles[j].alpha));
        }
    }
}

// Dessin du fond simulé
void DrawFondSimule() {
    DrawRectangle(0,0,LARGEUR,HAUTEUR/2, SKYBLUE);
    DrawRectangle(0,HAUTEUR/2,LARGEUR,HAUTEUR/2, DARKGREEN);
    DrawTriangle((Vector2){100,300},(Vector2){300,300},(Vector2){200,150}, GRAY);
    DrawTriangle((Vector2){250,300},(Vector2){450,300},(Vector2){350,120}, LIGHTGRAY);
    DrawTriangle((Vector2){400,300},(Vector2){600,300},(Vector2){500,180}, GRAY);
    DrawRectangle(100,HAUTEUR/2+50,80,60,BROWN);
    DrawTriangle((Vector2){100,HAUTEUR/2+50},(Vector2){180,HAUTEUR/2+50},(Vector2){140,HAUTEUR/2+20},RED);
    DrawRectangle(300,HAUTEUR/2+70,60,50,BROWN);
    DrawTriangle((Vector2){300,HAUTEUR/2+70},(Vector2){360,HAUTEUR/2+70},(Vector2){330,HAUTEUR/2+40},BLUE);
    DrawRectangle(500,HAUTEUR/2+60,70,55,BROWN);
    DrawTriangle((Vector2){500,HAUTEUR/2+60},(Vector2){570,HAUTEUR/2+60},(Vector2){535,HAUTEUR/2+30},RED);
}

int main(void)
{
    InitWindow(LARGEUR, HAUTEUR, "Dago Life - Brouillard De mada");
    SetTargetFPS(60);

    Nuage coucheProche[NB_NUAGES];
    Nuage coucheLointain[NB_NUAGES];

    InitNuages(coucheProche, NB_NUAGES, 0.1f, 0.3f);   // proche, plus lent
    InitNuages(coucheLointain, NB_NUAGES, 0.3f, 0.6f);  // lointain, plus rapide

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawFondSimule();

        UpdateNuages(coucheLointain, NB_NUAGES);
        DrawNuages(coucheLointain, NB_NUAGES);

        UpdateNuages(coucheProche, NB_NUAGES);
        DrawNuages(coucheProche, NB_NUAGES);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
