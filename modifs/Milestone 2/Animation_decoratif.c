#include "raylib.h"
#include <math.h>
#include "dlf.h"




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

        bg.cloud_offset += dt * 30;
        if (bg.cloud_offset > 960) bg.cloud_offset = 0;

        
        
        BeginDrawing();
        ClearBackground((Color){120,190,255,255});

        // Sol
        DrawRectangle(0,400,960,140,(Color){80,160,90,255});
        DrawRectangle(0,380,960,20,(Color){100,180,100,255});

        // Nuages
        DrawCircle((int)(100 - bg.cloud_offset),100,25,RAYWHITE);
        DrawCircle((int)(130 - bg.cloud_offset),95,30,RAYWHITE);
        DrawCircle((int)(160 - bg.cloud_offset),100,25,RAYWHITE);

        DrawCircle((int)(600 - bg.cloud_offset*0.5f),80,30,RAYWHITE);
        DrawCircle((int)(630 - bg.cloud_offset*0.5f),75,35,RAYWHITE);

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