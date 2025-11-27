#include "raylib.h"
#include <math.h>


typedef enum { IDLE, WALK, RUN } PlayerState;

typedef struct {
    Vector2 position;
    PlayerState state;
    float speed;
    int direction;     
    float animTimer;   
    float animPeriod;  
} Player;

typedef struct {
    Vector2 position;
    int direction;     
    float timer;
    float patrolRange;
    float speed;
} NPC;

typedef struct {
    float cloudOffset;
    float lightLevel;
} Background;



void DrawPlayer(Player p)
{
    float baseHeight = 80;
    float baseWidth = 30;

    // animation marche
    float offsetY = (p.state == WALK || p.state == RUN) ? sinf(p.animTimer * 10) * 3 : 0;

    Vector2 pos = p.position;
    pos.y += offsetY;

    // Ombre
    DrawEllipse(pos.x, pos.y + baseHeight / 2 + 10, 25, 6, Fade(BLACK, 0.3f));

    // Corps
    DrawRectangle(pos.x - baseWidth / 2, pos.y - baseHeight / 2, baseWidth, baseHeight, BLUE);

    // Tête
    DrawCircle(pos.x, pos.y - baseHeight / 2 - 20, 15, (Color){255,220,180,255});

    // Yeux
    DrawCircle(pos.x + p.direction * 5, pos.y - baseHeight / 2 - 22, 3, BLACK);

    // Bras
    DrawRectangle(pos.x - baseWidth / 2 - 10, pos.y - 20, 10, 40, (Color){255,220,180,255});
    DrawRectangle(pos.x + baseWidth / 2, pos.y - 20, 10, 40, (Color){255,220,180,255});

    // Jambes
    float legOffset = (p.state == WALK || p.state == RUN) ? sinf(p.animTimer * 10) * 10 : 0;
    DrawRectangle(pos.x - 10, pos.y + baseHeight / 2 - 10, 8, 40 + legOffset, DARKBLUE);
    DrawRectangle(pos.x + 2, pos.y + baseHeight / 2 - 10, 8, 40 - legOffset, DARKBLUE);
}

void UpdatePlayer(Player *p)
{
    float dt = GetFrameTime();
    bool moving = false;

    if (IsKeyDown(KEY_RIGHT)) { p->position.x += p->speed * dt; p->direction = 1; moving = true; }
    if (IsKeyDown(KEY_LEFT))  { p->position.x -= p->speed * dt; p->direction = -1; moving = true; }

    // Etat
    if (moving) {
        p->state = WALK;
        p->animTimer += dt;
    } else {
        p->state = IDLE;
        p->animTimer = 0;
    }

    // Limite écran
    if (p->position.x < 0) p->position.x = 0;
    if (p->position.x > 960) p->position.x = 960;
}

void DrawNPC(NPC npc)
{
    // Ombre
    DrawEllipse(npc.position.x, npc.position.y + 35, 20, 5, Fade(BLACK,0.3f));

    // Corps
    DrawRectangle(npc.position.x - 12, npc.position.y - 40, 24, 40, PURPLE);

    // Tête
    DrawCircle(npc.position.x, npc.position.y - 45, 12, (Color){255,200,160,255});
}

void UpdateNPC(NPC *npc, Player player)
{
    float dt = GetFrameTime();
    npc->timer += dt;

    
    npc->position.x += npc->direction * npc->speed * dt;
    if (npc->position.x < 200) npc->direction = 1;
    if (npc->position.x > 600) npc->direction = -1;

    // Regarder le joueur si proche
    if (fabs(player.position.x - npc->position.x) < 50) {
        npc->direction = (player.position.x > npc->position.x) ? 1 : -1;
    }
}



int main(void)
{
    InitWindow(960,540,"Animation dynamique Raylib - Joueur + PNJ + Décor");
    SetTargetFPS(60);

    Player player = { {480,360}, IDLE, 200, 1, 0, 0.15f };
    NPC npc = { {300,360}, 1, 0, 200, 60 };
    Background bg = {0, 1.0f};

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        
        UpdatePlayer(&player);
        UpdateNPC(&npc, player);

        bg.cloudOffset += dt * 30;
        if (bg.cloudOffset > 960) bg.cloudOffset = 0;

        
        
        BeginDrawing();
        ClearBackground((Color){120,190,255,255});

        // Sol
        DrawRectangle(0,400,960,140,(Color){80,160,90,255});
        DrawRectangle(0,380,960,20,(Color){100,180,100,255});

        // Nuages
        DrawCircle((int)(100 - bg.cloudOffset),100,25,RAYWHITE);
        DrawCircle((int)(130 - bg.cloudOffset),95,30,RAYWHITE);
        DrawCircle((int)(160 - bg.cloudOffset),100,25,RAYWHITE);

        DrawCircle((int)(600 - bg.cloudOffset*0.5f),80,30,RAYWHITE);
        DrawCircle((int)(630 - bg.cloudOffset*0.5f),75,35,RAYWHITE);

        // Bâtiments décoratifs
        DrawRectangle(100,250,200,130,(Color){170,150,130,255});
        DrawRectangle(500,240,300,150,(Color){150,130,110,255});

        // PNJ
        DrawNPC(npc);

        // Joueur
        DrawPlayer(player);

        DrawText("Tsindrio ny fleche gauche na droite raha hamindra",250,40,20,DARKBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}