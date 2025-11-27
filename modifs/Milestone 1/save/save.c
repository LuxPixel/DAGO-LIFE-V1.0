#include "raylib.h"
#include <stdio.h>

// Structure pour les données de sauvegarde
typedef struct {
    Vector2 position;
    int score;
    int level;
} SaveData;

// Fonction de sauvegarde
void SaveGame(SaveData data) {
    FILE *file = fopen("savefile.txt", "w");
    if (file != NULL) {
        fprintf(file, "%f %f %d %d\n", data.position.x, data.position.y, data.score, data.level);
        fclose(file);
    } else {
        TraceLog(LOG_WARNING, "Impossible d'ouvrir le fichier pour la sauvegarde.");
    }
}

// Fonction de chargement
SaveData LoadGame(void) {
    SaveData data = {0};
    FILE *file = fopen("savefile.txt", "r");
    if (file != NULL) {
        if (fscanf(file, "%f %f %d %d", &data.position.x, &data.position.y, &data.score, &data.level) != 4) {
            TraceLog(LOG_WARNING, "Fichier de sauvegarde corrompu ou invalide.");
            data = (SaveData){ .position = {100, 100}, .score = 0, .level = 1 };
        }
        fclose(file);
    } else {
        TraceLog(LOG_WARNING, "Fichier de sauvegarde introuvable.");
    }
    return data;
}

int main(void) {
    InitWindow(800, 600, "Sauvegarde avec Raylib");
    SetTargetFPS(60);

    SaveData player = { .position = {100, 100}, .score = 0, .level = 1 };

    while (!WindowShouldClose()) {
        // Déplacement fictif
        if (IsKeyDown(KEY_RIGHT)) player.position.x += 2.0f;
        if (IsKeyDown(KEY_LEFT))  player.position.x -= 2.0f;

        // Sauvegarder avec la touche S
        if (IsKeyPressed(KEY_S)) SaveGame(player);

        // Charger avec la touche L
        if (IsKeyPressed(KEY_L)) player = LoadGame();

        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Deplace-toi avec les fleches", 10, 10, 20, DARKGRAY);
            DrawText("S = Sauvegarder | L = Charger", 10, 40, 20, BLUE);
            DrawCircleV(player.position, 20, RED);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
