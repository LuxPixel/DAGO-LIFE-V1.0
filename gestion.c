#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LIGHTS 20
#define MAX_BUILDINGS 10
#define MAX_CARS 5

// Types de lumières artificielles
typedef enum {
    LIGHT_TYPE_ROOM,        // Lumière intérieure maison
    LIGHT_TYPE_STREET,      // Lampadaire JIRAMA (Madagascar)
    LIGHT_TYPE_CAR_HEADLIGHT, // Phare avant voiture
    LIGHT_TYPE_CAR_TAILLIGHT, // Feu arrière voiture
    LIGHT_TYPE_FLASHLIGHT,  // Lampe torche
    LIGHT_TYPE_NEON         // Néon/enseigne
} LightType;

// État de la lumière
typedef enum {
    STATE_OFF,
    STATE_ON,
    STATE_FLICKERING,    // Clignotement (défectueux)
    STATE_PULSING,       // Variation d'intensité
    STATE_EMERGENCY      // Mode urgence (rouge clignotant)
} LightState;

// Structure d'une lumière
typedef struct {
    Vector2 position;
    LightType type;
    LightState state;
    Color color;
    float intensity;        // 0.0 à 1.0
    float radius;
    float angle;           // Pour les spots directionnels
    float coneAngle;       // Angle du cône pour phares
    bool isDirectional;    // Si la lumière a une direction (phares)
    Vector2 direction;
    
    // Animation
    float flickerTimer;
    float pulseTimer;
    float baseIntensity;
    
    // Consommation énergétique (simulation)
    float powerConsumption;
    bool isEcoMode;
} AmbientLight;

// Structure bâtiment
typedef struct {
    Rectangle rect;
    Color wallColor;
    Color roofColor;
    bool hasWindows;
    int numWindows;
    int lightIndices[4];   // Indices des lumières associées
    int numLights;
    bool isPowered;        // Avec ou sans électricité (JIRAMA)
} Building;

// Structure voiture
typedef struct {
    Vector2 position;
    float rotation;
    float speed;
    Color bodyColor;
    int headlightIndices[2];
    int taillightIndices[2];
    bool engineOn;
    bool headlightsOn;
} Car;

// Variables globales
static AmbientLight lights[MAX_LIGHTS];
static int lightCount = 0;
static Building buildings[MAX_BUILDINGS];
static int buildingCount = 0;
static Car cars[MAX_CARS];
static int carCount = 0;
static bool isNight = true;
static float globalTime = 0;
static bool jiramaPowerOutage = false;  // Coupure JIRAMA
static float powerOutageTimer = 0;

// Fonction pour créer une lumière
int CreateLight(Vector2 pos, LightType type, Color color, float radius, float intensity) {
    if (lightCount >= MAX_LIGHTS) return -1;
    int idx = lightCount++;
    AmbientLight* light = &lights[idx];
    
    light->position = pos;
    light->type = type;
    light->state = STATE_ON;
    light->color = color;
    light->intensity = intensity;
    light->baseIntensity = intensity;
    light->radius = radius;
    light->angle = 0;
    light->coneAngle = 45.0f;
    light->isDirectional = false;
    light->direction = (Vector2){1, 0};
    light->flickerTimer = 0;
    light->pulseTimer = 0;
    light->isEcoMode = false;
    
    // Consommation selon le type
    switch(type) {
        case LIGHT_TYPE_ROOM: light->powerConsumption = 60.0f; break;
        case LIGHT_TYPE_STREET: light->powerConsumption = 150.0f; break;
        case LIGHT_TYPE_CAR_HEADLIGHT: light->powerConsumption = 55.0f; break;
        case LIGHT_TYPE_CAR_TAILLIGHT: light->powerConsumption = 5.0f; break;
        case LIGHT_TYPE_FLASHLIGHT: light->powerConsumption = 10.0f; break;
        case LIGHT_TYPE_NEON: light->powerConsumption = 40.0f; break;
        default: light->powerConsumption = 50.0f;
    }
    
    return idx;
}

// Créer un bâtiment avec lumières intérieures
void CreateHouse(float x, float y, float w, float h, Color wallColor) {
    if (buildingCount >= MAX_BUILDINGS) return;
    
    int idx = buildingCount++;
    Building* b = &buildings[idx];
    b->rect = (Rectangle){x, y, w, h};
    b->wallColor = wallColor;
    b->roofColor = (Color){139, 69, 19, 255}; // Marron toit
    b->hasWindows = true;
    b->numWindows = 3;
    b->numLights = 0;
    b->isPowered = true;
    
    // Ajouter des lumières intérieures (fenêtres éclairées)
    for (int i = 0; i < 3 && lightCount < MAX_LIGHTS; i++) {
        float wx = x + 20 + i * (w/3);
        float wy = y + h/2;
        
        // Lumière chaude pour maison
        Color warmLight = (Color){255, 220, 150, 255};
        int lid = CreateLight((Vector2){wx, wy}, LIGHT_TYPE_ROOM, warmLight, 80, 0.8f);
        
        if (lid >= 0) {
            b->lightIndices[b->numLights++] = lid;
        }
    }
}

// Créer un lampadaire JIRAMA style Madagascar
void CreateStreetLight(float x, float y) {
    // Lumière blanche/jaune de lampadaire
    Color streetColor = (Color){255, 250, 200, 255};
    int lid = CreateLight((Vector2){x, y}, LIGHT_TYPE_STREET, streetColor, 150, 1.0f);
    
    if (lid >= 0) {
        lights[lid].isEcoMode = true; // Lampadaires souvent éco
    }
}

// Créer une voiture avec phares
void CreateCar(float x, float y, Color color) {
    if (carCount >= MAX_CARS) return;
    
    int idx = carCount++;
    Car* c = &cars[idx];
    c->position = (Vector2){x, y};
    c->rotation = 0;
    c->speed = 0;
    c->bodyColor = color;
    c->engineOn = true;
    c->headlightsOn = true;
    
    // Phares avant (blancs)
    Vector2 frontLeft = {x - 25, y - 10};
    Vector2 frontRight = {x - 25, y + 10};
    
    c->headlightIndices[0] = CreateLight(frontLeft, LIGHT_TYPE_CAR_HEADLIGHT, WHITE, 120, 1.0f);
    c->headlightIndices[1] = CreateLight(frontRight, LIGHT_TYPE_CAR_HEADLIGHT, WHITE, 120, 1.0f);
    
    // Configurer comme spots directionnels
    for (int i = 0; i < 2; i++) {
        if (c->headlightIndices[i] >= 0) {
            lights[c->headlightIndices[i]].isDirectional = true;
            lights[c->headlightIndices[i]].coneAngle = 30.0f;
            lights[c->headlightIndices[i]].direction = (Vector2){-1, 0};
        }
    }
    
    // Feux arrière (rouges)
    Vector2 rearLeft = {x + 25, y - 10};
    Vector2 rearRight = {x + 25, y + 10};
    
    c->taillightIndices[0] = CreateLight(rearLeft, LIGHT_TYPE_CAR_TAILLIGHT, RED, 40, 0.6f);
    c->taillightIndices[1] = CreateLight(rearRight, LIGHT_TYPE_CAR_TAILLIGHT, RED, 40, 0.6f);
}

// Mettre à jour le comportement des lumières
void UpdateLights(float dt) {
    globalTime += dt;
    
    // Gestion coupures JIRAMA aléatoires
    if (isNight && !jiramaPowerOutage) {
        if (GetRandomValue(0, 1000) == 0) { // Rare
            jiramaPowerOutage = true;
            powerOutageTimer = GetRandomValue(2, 10);
        }
    }
    
    if (jiramaPowerOutage) {
        powerOutageTimer -= dt;
        if (powerOutageTimer <= 0) {
            jiramaPowerOutage = false;
        }
    }
    
    for (int i = 0; i < lightCount; i++) {
        AmbientLight* light = &lights[i];
        
        // Mode éco réduit l'intensité
        float targetIntensity = light->isEcoMode ? light->baseIntensity * 0.6f : light->baseIntensity;
        
        // Comportement selon l'état
        switch(light->state) {
            case STATE_OFF:
                light->intensity = 0;
                break;
                
            case STATE_ON:
                // Gestion coupures pour lampadaires et maisons
                if ((light->type == LIGHT_TYPE_STREET || light->type == LIGHT_TYPE_ROOM) 
                    && jiramaPowerOutage) {
                    light->intensity = 0;
                } else {
                    light->intensity = targetIntensity;
                }
                break;
                
            case STATE_FLICKERING:
                light->flickerTimer += dt * 10;
                if (fmod(light->flickerTimer, 1.0f) > 0.7f) {
                    light->intensity = targetIntensity;
                } else {
                    light->intensity = 0;
                }
                // Retour à normal aléatoirement
                if (GetRandomValue(0, 100) == 0) light->state = STATE_ON;
                break;
                
            case STATE_PULSING:
                light->pulseTimer += dt * 2;
                light->intensity = targetIntensity * (0.5f + 0.5f * sinf(light->pulseTimer));
                break;
                
            case STATE_EMERGENCY:
                light->pulseTimer += dt * 5;
                light->intensity = (fmod(light->pulseTimer, 1.0f) > 0.5f) ? targetIntensity : 0;
                light->color = RED;
                break;
        }
        
        // Variation naturelle subtile
        if (light->state == STATE_ON && light->intensity > 0) {
            light->intensity += sinf(globalTime * 2 + i) * 0.02f;
            if (light->intensity < 0) light->intensity = 0;
            if (light->intensity > 1) light->intensity = 1;
        }
    }
}

// Dessiner la lumière avec effet de glow
void DrawLightEffect(AmbientLight* light) {
    if (light->intensity <= 0) return;
    
    int alpha = (int)(light->intensity * 150);
    Color glowColor = light->color;
    glowColor.a = alpha;
    
    // Gradient radial pour effet de lumière
    for (float r = light->radius; r > 0; r -= 10) {
        float ratio = r / light->radius;
        Color c = glowColor;
        c.a = (int)(alpha * (1.0f - ratio) * 0.3f);
        DrawCircle((int)light->position.x, (int)light->position.y, r, c);
    }
    
    // Cœur brillant
    Color core = light->color;
    core.a = (int)(255 * light->intensity);
    DrawCircle((int)light->position.x, (int)light->position.y, 8, core);
    DrawCircle((int)light->position.x, (int)light->position.y, 4, WHITE);
    
    // Pour les spots directionnels (phares), dessiner un cône
    if (light->isDirectional && light->intensity > 0) {
        Vector2 dir = Vector2Normalize(light->direction);
        float angle = atan2f(dir.y, dir.x) * RAD2DEG;
        
        Vector2 p1 = light->position;
        Vector2 p2 = {
            light->position.x + cosf((angle - light->coneAngle/2) * DEG2RAD) * light->radius,
            light->position.y + sinf((angle - light->coneAngle/2) * DEG2RAD) * light->radius
        };
        Vector2 p3 = {
            light->position.x + cosf((angle + light->coneAngle/2) * DEG2RAD) * light->radius,
            light->position.y + sinf((angle + light->coneAngle/2) * DEG2RAD) * light->radius
        };
        
        Color coneColor = light->color;
        coneColor.a = (int)(50 * light->intensity);
        DrawTriangle(p1, p2, p3, coneColor);
    }
}

// Dessiner la scène
void DrawScene() {
    // *** SEULE MODIFICATION : AJOUT DE isNight POUR LE FOND ***
    if (isNight) {
        // Fond nocturne
        ClearBackground((Color){10, 10, 30, 255});
        
        // Étoiles
        for (int i = 0; i < 50; i++) {
            int x = (i * 137) % GetScreenWidth();
            int y = (i * 89) % (GetScreenHeight()/2);
            DrawPixel(x, y, (Color){255, 255, 255, (unsigned char)(100 + 50 * sinf(globalTime + i))});
        }
        
        // Lune
        DrawCircle(GetScreenWidth() - 100, 80, 30, (Color){240, 240, 220, 255});
        DrawCircle(GetScreenWidth() - 85, 75, 25, (Color){10, 10, 30, 255}); // Cratère
    } else {
        // Fond de jour
        ClearBackground((Color){135, 206, 235, 255}); // Bleu ciel
        
        // Soleil
        DrawCircle(GetScreenWidth() - 100, 80, 40, (Color){255, 255, 100, 255});
        
        // Nuages
        DrawCircle(200, 100, 40, (Color){255, 255, 255, 200});
        DrawCircle(240, 80, 35, (Color){255, 255, 255, 200});
        DrawCircle(280, 110, 45, (Color){255, 255, 255, 200});
    }
    // *** FIN DE LA MODIFICATION ***
    
    // Sol
    DrawRectangle(0, GetScreenHeight() - 100, GetScreenWidth(), 100, (Color){40, 40, 40, 255});
    
    // Route
    DrawRectangle(0, GetScreenHeight() - 80, GetScreenWidth(), 60, (Color){60, 60, 60, 255});
    // Lignes route
    for (int i = 0; i < GetScreenWidth(); i += 60) {
        DrawRectangle(i, GetScreenHeight() - 55, 30, 4, YELLOW);
    }
    
    // Dessiner les bâtiments
    for (int i = 0; i < buildingCount; i++) {
        Building* b = &buildings[i];
        
        // Mur
        DrawRectangleRec(b->rect, b->wallColor);
        // Toit
        DrawTriangle(
            (Vector2){b->rect.x - 10, b->rect.y},
            (Vector2){b->rect.x + b->rect.width/2, b->rect.y - 40},
            (Vector2){b->rect.x + b->rect.width + 10, b->rect.y},
            b->roofColor
        );
        
        // Fenêtres
        for (int j = 0; j < b->numWindows; j++) {
            float wx = b->rect.x + 15 + j * (b->rect.width/3);
            float wy = b->rect.y + 30;
            
            // Vérifier si la lumière correspondante est allumée
            bool isLit = false;
            if (j < b->numLights) {
                isLit = lights[b->lightIndices[j]].intensity > 0.1f;
            }
            
            Color winColor = isLit ? (Color){255, 220, 150, 255} : (Color){30, 30, 50, 255};
            DrawRectangle((int)wx, (int)wy, 20, 30, winColor);
            DrawRectangleLines((int)wx, (int)wy, 20, 30, DARKGRAY);
        }
        
        // Porte
        DrawRectangle((int)(b->rect.x + b->rect.width/2 - 15), 
                     (int)(b->rect.y + b->rect.height - 50), 30, 50, DARKBROWN);
    }
    
    // Dessiner les lampadaires JIRAMA
    for (int i = 0; i < lightCount; i++) {
        if (lights[i].type == LIGHT_TYPE_STREET) {
            float x = lights[i].position.x;
            float y = lights[i].position.y;
            
            // Poteau
            DrawRectangle((int)x - 3, (int)y, 6, (int)(GetScreenHeight() - 100 - y), DARKGRAY);
            // Bras
            DrawRectangle((int)x - 3, (int)y, 25, 4, DARKGRAY);
            // Luminaire
            DrawCircle((int)x + 20, (int)y + 5, 8, GRAY);
        }
    }
    
    // Dessiner les voitures
    for (int i = 0; i < carCount; i++) {
        Car* c = &cars[i];
        
        // Corps
        DrawRectanglePro(
            (Rectangle){c->position.x, c->position.y, 60, 30},
            (Vector2){30, 15},
            c->rotation,
            c->bodyColor
        );
        
        // Toit
        DrawRectanglePro(
            (Rectangle){c->position.x, c->position.y, 35, 20},
            (Vector2){17, 10},
            c->rotation,
            (Color){50, 50, 50, 255}
        );
        
        // Mise à jour position phares
        float rad = c->rotation * DEG2RAD;
        float cosR = cosf(rad);
        float sinR = sinf(rad);
        
        // Phares avant
        for (int j = 0; j < 2; j++) {
            int lid = c->headlightIndices[j];
            if (lid >= 0) {
                float offsetY = (j == 0) ? -10 : 10;
                lights[lid].position.x = c->position.x + (-25 * cosR - offsetY * sinR);
                lights[lid].position.y = c->position.y + (-25 * sinR + offsetY * cosR);
                lights[lid].direction = (Vector2){-cosR, -sinR};
                lights[lid].angle = c->rotation;
            }
        }
        
        // Feux arrière
        for (int j = 0; j < 2; j++) {
            int lid = c->taillightIndices[j];
            if (lid >= 0) {
                float offsetY = (j == 0) ? -10 : 10;
                lights[lid].position.x = c->position.x + (25 * cosR - offsetY * sinR);
                lights[lid].position.y = c->position.y + (25 * sinR + offsetY * cosR);
            }
        }
    }
    
    // Dessiner les effets de lumière (additive blending)
    BeginBlendMode(BLEND_ADDITIVE);
    for (int i = 0; i < lightCount; i++) {
        DrawLightEffect(&lights[i]);
    }
    EndBlendMode();
    
    // Interface
    DrawRectangle(10, 10, 300, 140, (Color){0, 0, 0, 200});
    DrawText("CONTRÔLES LUMIÈRES", 20, 15, 20, WHITE);
    DrawText("[1-6] Sélectionner type | [E] Éco mode | [F] Flicker", 20, 40, 10, GRAY);
    DrawText("[P] Pulse | [O] On/Off | [R] Emergency | [SPACE] JIRAMA cut", 20, 55, 10, GRAY);
    DrawText("[N] Jour/Nuit", 20, 70, 10, GRAY);
    
    // Stats
    int activeLights = 0;
    float totalPower = 0;
    for (int i = 0; i < lightCount; i++) {
        if (lights[i].intensity > 0) {
            activeLights++;
            totalPower += lights[i].powerConsumption * lights[i].intensity;
        }
    }
    
    DrawText(TextFormat("Lumières actives: %d/%d", activeLights, lightCount), 20, 90, 12, GREEN);
    DrawText(TextFormat("Conso: %.0f W", totalPower), 20, 105, 12, YELLOW);
    
    if (jiramaPowerOutage) {
        DrawText("COUPURE JIRAMA!", 20, 125, 14, RED);
    }
}

int main(void) {
    const int screenWidth = 1200;
    const int screenHeight = 800;
    
    InitWindow(screenWidth, screenHeight, "Gestion Lumières Ambiantes - JIRAMA & Co");
    SetTargetFPS(60);
    
    // Créer la scène
    // Maisons
    CreateHouse(100, 400, 120, 100, (Color){200, 180, 160, 255});
    CreateHouse(300, 380, 140, 120, (Color){180, 160, 140, 255});
    CreateHouse(500, 410, 100, 90, (Color){220, 200, 180, 255});
    
    // Lampadaires JIRAMA
    CreateStreetLight(200, 300);
    CreateStreetLight(450, 300);
    CreateStreetLight(700, 300);
    CreateStreetLight(950, 300);
    
    // Voitures
    CreateCar(600, 550, BLUE);
    CreateCar(800, 650, RED);
    
    // Lampe torche joueur (contrôlée par souris)
    int flashlight = CreateLight((Vector2){0, 0}, LIGHT_TYPE_FLASHLIGHT, WHITE, 100, 0.9f);
    lights[flashlight].isDirectional = true;
    lights[flashlight].coneAngle = 25.0f;
    
    int selectedType = 0;
    
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        // Contrôles
        if (IsKeyPressed(KEY_ONE)) selectedType = 0;
        if (IsKeyPressed(KEY_TWO)) selectedType = 1;
        if (IsKeyPressed(KEY_THREE)) selectedType = 2;
        if (IsKeyPressed(KEY_FOUR)) selectedType = 3;
        if (IsKeyPressed(KEY_FIVE)) selectedType = 4;
        if (IsKeyPressed(KEY_SIX)) selectedType = 5;
        
        // Mettre à jour lampe torche souris
        lights[flashlight].position = GetMousePosition();
        Vector2 mouseDelta = GetMouseDelta();
        if (Vector2Length(mouseDelta) > 0.1f) {
            lights[flashlight].direction = Vector2Normalize(mouseDelta);
            lights[flashlight].angle = atan2f(mouseDelta.y, mouseDelta.x) * RAD2DEG;
        }
        
        // Actions sur lumières sélectionnées
        if (IsKeyPressed(KEY_O)) {
            for (int i = 0; i < lightCount; i++) {
                if (lights[i].type == selectedType) {
                    lights[i].state = (lights[i].state == STATE_OFF) ? STATE_ON : STATE_OFF;
                }
            }
        }
        
        if (IsKeyPressed(KEY_E)) {
            for (int i = 0; i < lightCount; i++) {
                if (lights[i].type == selectedType) {
                    lights[i].isEcoMode = !lights[i].isEcoMode;
                }
            }
        }
        
        if (IsKeyPressed(KEY_F)) {
            for (int i = 0; i < lightCount; i++) {
                if (lights[i].type == selectedType) {
                    lights[i].state = STATE_FLICKERING;
                }
            }
        }
        
        if (IsKeyPressed(KEY_P)) {
            for (int i = 0; i < lightCount; i++) {
                if (lights[i].type == selectedType) {
                    lights[i].state = STATE_PULSING;
                }
            }
        }
        
        if (IsKeyPressed(KEY_R)) {
            for (int i = 0; i < lightCount; i++) {
                if (lights[i].type == selectedType) {
                    lights[i].state = STATE_EMERGENCY;
                }
            }
        }
        
        if (IsKeyPressed(KEY_SPACE)) {
            jiramaPowerOutage = !jiramaPowerOutage;
            if (jiramaPowerOutage) powerOutageTimer = 10;
        }
        
        if (IsKeyPressed(KEY_N)) {
            isNight = !isNight;
        }
        
     // === Déplacement automatique horizontal de la voiture 0 ===
float carSpeed = 150.0f; // pixels par seconde
cars[0].position.x += carSpeed * dt; // avancer vers la droite

// Si elle dépasse le bord droit, revenir à gauche
if (cars[0].position.x > GetScreenWidth() + 30) {
    cars[0].position.x = -30; // repositionne légèrement hors écran à gauche
}

// Maintien sur la route (axe Y fixe)
cars[0].position.y = GetScreenHeight() - 80 + 30; // milieu de la route
        UpdateLights(dt);
        
        BeginDrawing();
        DrawScene();
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
