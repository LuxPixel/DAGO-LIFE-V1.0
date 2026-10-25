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
    float cone_angle;       // Angle du cône pour phares
    bool is_directional;    // Si la lumière a une direction (phares)
    Vector2 direction;
    
    // Animation
    float flicker_timer;
    float pulse_timer;
    float base_intensity;
    
    // Consommation énergétique (simulation)
    float power_consumption;
    bool is_eco_mode;
} AmbientLight;

// Structure bâtiment
typedef struct {
    Rectangle rect;
    Color wall_color;
    Color roof_color;
    bool has_windows;
    int num_windows;
    int light_indices[4];   // Indices des lumières associées
    int num_lights;
    bool is_powered;        // Avec ou sans électricité (JIRAMA)
} Building;

// Structure voiture
typedef struct {
    Vector2 position;
    float rotation;
    float speed;
    Color body_color;
    int head_light_indices[2];
    int tail_light_indices[2];
    bool engine_on;
    bool head_lights_on;
} Car;

// Variables globales
static AmbientLight lights[MAX_LIGHTS];
static int light_count = 0;
static Building buildings[MAX_BUILDINGS];
static int building_count = 0;
static Car cars[MAX_CARS];
static int car_count = 0;
static bool is_night = true;
static float global_time = 0;
static bool jirama_power_outage = false;  // Coupure JIRAMA
static float power_outage_timer = 0;
static RenderTexture2D light_mask;

// Dessine un cône directionnel dans le masque (version générique)
void DrawConeLightMask(Vector2 origin, Vector2 dir, float length, float half_width, Color core)
{
    Vector2 n = Vector2Normalize(dir);
    Vector2 perp = (Vector2){ -n.y, n.x };

    Vector2 tipL = { origin.x + n.x * length - perp.x * half_width,
                     origin.y + n.y * length - perp.y * half_width };
    Vector2 tipR = { origin.x + n.x * length + perp.x * half_width,
                     origin.y + n.y * length + perp.y * half_width };

    // Triangle principal du cône
    DrawTriangle(origin, tipL, tipR, core);

    // Halo doux à la base (facultatif, pour adoucir)
    Color fade = { core.r, core.g, core.b, 0 };
    Color halo = { core.r, core.g, core.b, (unsigned char)(core.a / 3) };
    DrawCircleGradient(origin.x + n.x * length,
                       origin.y + n.y * length,
                       half_width, halo, fade);
}

void DrawLightMask(void)
{
    if (!is_night) return;   // Pas de masque en plein jour

    BeginTextureMode(light_mask);
        // 1. Obscurité ambiante (nuit)
        ClearBackground((Color){ 5, 5, 20, 220 });

        // 2. Percer la lumière
        BeginBlendMode(BLEND_SUBTRACT_COLORS);  // ou BLEND_ALPHA selon l'effet voulu
        // Astuce : on utilise BLEND_ALPHA avec un gradient blanc→transparent
        EndBlendMode();

        BeginBlendMode(BLEND_ALPHA);
        for (int i = 0; i < light_count; i++) {
            AmbientLight* L = &lights[i];
            if (L->intensity <= 0.05f) continue;

            unsigned char a = (unsigned char)(255 * L->intensity);

            if (L->is_directional) {
                // Cône pour phares / lampe torche
                Color core = { L->color.r, L->color.g, L->color.b, a };
                float half = tanf(L->cone_angle * 0.5f * DEG2RAD) * L->radius;
                DrawConeLightMask(L->position, L->direction, L->radius, half, core);
            } else {
                // Lumière ronde : gradient blanc centre → transparent bord
                Color center = { L->color.r, L->color.g, L->color.b, a };
                Color edge   = { L->color.r, L->color.g, L->color.b, 0 };
                DrawCircleGradient((int)L->position.x, (int)L->position.y,
                                   L->radius, center, edge);
            }
        }
        EndBlendMode();
    EndTextureMode();
}

// Fonction pour créer une lumière
int CreateLight(Vector2 pos, LightType type, Color color, float radius, float intensity) {
    if (light_count >= MAX_LIGHTS) return -1;
    int idx = light_count++;
    AmbientLight* light = &lights[idx];
    
    light->position = pos;
    light->type = type;
    light->state = STATE_ON;
    light->color = color;
    light->intensity = intensity;
    light->base_intensity = intensity;
    light->radius = radius;
    light->angle = 0;
    light->cone_angle = 45.0f;
    light->is_directional = false;
    light->direction = (Vector2){1, 0};
    light->flicker_timer = 0;
    light->pulse_timer = 0;
    light->is_eco_mode = false;
    
    // Consommation selon le type
    switch(type) {
        case LIGHT_TYPE_ROOM: light->power_consumption = 60.0f; break;
        case LIGHT_TYPE_STREET: light->power_consumption = 150.0f; break;
        case LIGHT_TYPE_CAR_HEADLIGHT: light->power_consumption = 55.0f; break;
        case LIGHT_TYPE_CAR_TAILLIGHT: light->power_consumption = 5.0f; break;
        case LIGHT_TYPE_FLASHLIGHT: light->power_consumption = 10.0f; break;
        case LIGHT_TYPE_NEON: light->power_consumption = 40.0f; break;
        default: light->power_consumption = 50.0f;
    }
    
    return idx;
}

// Créer un bâtiment avec lumières intérieures
void CreateHouse(float x, float y, float w, float h, Color wall_color) {
    if (building_count >= MAX_BUILDINGS) return;
    
    int idx = building_count++;
    Building* b = &buildings[idx];
    b->rect = (Rectangle){x, y, w, h};
    b->wall_color = wall_color;
    b->roof_color = (Color){139, 69, 19, 255}; // Marron toit
    b->has_windows = true;
    b->num_windows = 3;
    b->num_lights = 0;
    b->is_powered = true;
    
    // Ajouter des lumières intérieures (fenêtres éclairées)
    for (int i = 0; i < 3 && light_count < MAX_LIGHTS; i++) {
        float wx = x + 20 + i * (w/3);
        float wy = y + h/2;
        
        // Lumière chaude pour maison
        Color warmLight = (Color){255, 220, 150, 255};
        int lid = CreateLight((Vector2){wx, wy}, LIGHT_TYPE_ROOM, warmLight, 80, 0.8f);
        
        if (lid >= 0) {
            b->light_indices[b->num_lights++] = lid;
        }
    }
}

// Créer un lampadaire JIRAMA style Madagascar
void CreateStreetLight(float x, float y) {
    // Lumière blanche/jaune de lampadaire
    Color street_color = (Color){255, 250, 200, 255};
    int lid = CreateLight((Vector2){x, y}, LIGHT_TYPE_STREET, street_color, 150, 1.0f);
    
    if (lid >= 0) {
        lights[lid].is_eco_mode = true; // Lampadaires souvent éco
    }
}

// Créer une voiture avec phares
void CreateCar(float x, float y, Color color) {
    if (car_count >= MAX_CARS) return;
    
    int idx = car_count++;
    Car* c = &cars[idx];
    c->position = (Vector2){x, y};
    c->rotation = 0;
    c->speed = 0;
    c->body_color = color;
    c->engine_on = true;
    c->head_lights_on = true;
    
    // Phares avant (blancs)
    Vector2 front_left = {x - 25, y - 10};
    Vector2 front_right = {x - 25, y + 10};
    
    c->head_light_indices[0] = CreateLight(front_left, LIGHT_TYPE_CAR_HEADLIGHT, WHITE, 120, 1.0f);
    c->head_light_indices[1] = CreateLight(front_right, LIGHT_TYPE_CAR_HEADLIGHT, WHITE, 120, 1.0f);
    
    // Configurer comme spots directionnels
    for (int i = 0; i < 2; i++) {
        if (c->head_light_indices[i] >= 0) {
            lights[c->head_light_indices[i]].is_directional = true;
            lights[c->head_light_indices[i]].cone_angle = 30.0f;
            lights[c->head_light_indices[i]].direction = (Vector2){-1, 0};
        }
    }
    
    // Feux arrière (rouges)
    Vector2 rear_left = {x + 25, y - 10};
    Vector2 rear_right = {x + 25, y + 10};
    
    c->tail_light_indices[0] = CreateLight(rear_left, LIGHT_TYPE_CAR_TAILLIGHT, RED, 40, 0.6f);
    c->tail_light_indices[1] = CreateLight(rear_right, LIGHT_TYPE_CAR_TAILLIGHT, RED, 40, 0.6f);
}

// Mettre à jour le comportement des lumières
void UpdateLights(float dt) {
    global_time += dt;
    
    // Gestion coupures JIRAMA aléatoires
    if (is_night && !jirama_power_outage) {
        if (GetRandomValue(0, 1000) == 0) { // Rare
            jirama_power_outage = true;
            power_outage_timer = GetRandomValue(2, 10);
        }
    }
    
    if (jirama_power_outage) {
        power_outage_timer -= dt;
        if (power_outage_timer <= 0) {
            jirama_power_outage = false;
        }
    }
    
    for (int i = 0; i < light_count; i++) {
        AmbientLight* light = &lights[i];
        
        // Mode éco réduit l'intensité
        float target_intensity = light->is_eco_mode ? light->base_intensity * 0.6f : light->base_intensity;
        
        // Comportement selon l'état
        switch(light->state) {
            case STATE_OFF:
                light->intensity = 0;
                break;
                
            case STATE_ON:
                // Gestion coupures pour lampadaires et maisons
                if ((light->type == LIGHT_TYPE_STREET || light->type == LIGHT_TYPE_ROOM) 
                    && jirama_power_outage) {
                    light->intensity = 0;
                } else {
                    light->intensity = target_intensity;
                }
                break;
                
            case STATE_FLICKERING:
                light->flicker_timer += dt * 10;
                if (fmod(light->flicker_timer, 1.0f) > 0.7f) {
                    light->intensity = target_intensity;
                } else {
                    light->intensity = 0;
                }
                // Retour à normal aléatoirement
                if (GetRandomValue(0, 100) == 0) light->state = STATE_ON;
                break;
                
            case STATE_PULSING:
                light->pulse_timer += dt * 2;
                light->intensity = target_intensity * (0.5f + 0.5f * sinf(light->pulse_timer));
                break;
                
            case STATE_EMERGENCY:
                light->pulse_timer += dt * 5;
                light->intensity = (fmod(light->pulse_timer, 1.0f) > 0.5f) ? target_intensity : 0;
                light->color = RED;
                break;
        }
        
        // Variation naturelle subtile
        if (light->state == STATE_ON && light->intensity > 0) {
            light->intensity += sinf(global_time * 2 + i) * 0.02f;
            if (light->intensity < 0) light->intensity = 0;
            if (light->intensity > 1) light->intensity = 1;
        }
    }
}

// Dessiner la lumière avec effet de glow
void DrawLightEffect(AmbientLight* light) {
    if (light->intensity <= 0) return;
    
    int alpha = (int)(light->intensity * 150);
    Color glow_color = light->color;
    glow_color.a = alpha;
    
    // Gradient radial pour effet de lumière
    for (float r = light->radius; r > 0; r -= 10) {
        float ratio = r / light->radius;
        Color c = glow_color;
        c.a = (int)(alpha * (1.0f - ratio) * 0.3f);
        DrawCircle((int)light->position.x, (int)light->position.y, r, c);
    }
    
    // Cœur brillant
    Color core = light->color;
    core.a = (int)(255 * light->intensity);
    DrawCircle((int)light->position.x, (int)light->position.y, 8, core);
    DrawCircle((int)light->position.x, (int)light->position.y, 4, WHITE);
    
    // Pour les spots directionnels (phares), dessiner un cône
    if (light->is_directional && light->intensity > 0) {
        Vector2 dir = Vector2Normalize(light->direction);
        float angle = atan2f(dir.y, dir.x) * RAD2DEG;
        
        Vector2 p1 = light->position;
        Vector2 p2 = {
            light->position.x + cosf((angle - light->cone_angle/2) * DEG2RAD) * light->radius,
            light->position.y + sinf((angle - light->cone_angle/2) * DEG2RAD) * light->radius
        };
        Vector2 p3 = {
            light->position.x + cosf((angle + light->cone_angle/2) * DEG2RAD) * light->radius,
            light->position.y + sinf((angle + light->cone_angle/2) * DEG2RAD) * light->radius
        };
        
        Color cone_color = light->color;
        cone_color.a = (int)(50 * light->intensity);
        DrawTriangle(p1, p2, p3, cone_color);
    }
}

// Dessiner la scène
void DrawScene() {
    // *** SEULE MODIFICATION : AJOUT DE is_night POUR LE FOND ***
    if (is_night) {
        // Fond nocturne
        ClearBackground((Color){10, 10, 30, 255});
        
        // Étoiles
        for (int i = 0; i < 50; i++) {
            int x = (i * 137) % GetScreenWidth();
            int y = (i * 89) % (GetScreenHeight()/2);
            DrawPixel(x, y, (Color){255, 255, 255, (unsigned char)(100 + 50 * sinf(global_time + i))});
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
    for (int i = 0; i < building_count; i++) {
        Building* b = &buildings[i];
        
        // Mur
        DrawRectangleRec(b->rect, b->wall_color);
        // Toit
        DrawTriangle(
            (Vector2){b->rect.x - 10, b->rect.y},
            (Vector2){b->rect.x + b->rect.width/2, b->rect.y - 40},
            (Vector2){b->rect.x + b->rect.width + 10, b->rect.y},
            b->roof_color
        );
        
        // Fenêtres
        for (int j = 0; j < b->num_windows; j++) {
            float wx = b->rect.x + 15 + j * (b->rect.width/3);
            float wy = b->rect.y + 30;
            
            // Vérifier si la lumière correspondante est allumée
            bool is_lit = false;
            if (j < b->num_lights) {
                is_lit = lights[b->light_indices[j]].intensity > 0.1f;
            }
            
            Color win_color = is_lit ? (Color){255, 220, 150, 255} : (Color){30, 30, 50, 255};
            DrawRectangle((int)wx, (int)wy, 20, 30, win_color);
            DrawRectangleLines((int)wx, (int)wy, 20, 30, DARKGRAY);
        }
        
        // Porte
        DrawRectangle((int)(b->rect.x + b->rect.width/2 - 15), 
                     (int)(b->rect.y + b->rect.height - 50), 30, 50, DARKBROWN);
    }
    
    // Dessiner les lampadaires JIRAMA
    for (int i = 0; i < light_count; i++) {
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
    for (int i = 0; i < car_count; i++) {
        Car* c = &cars[i];
        
        // Corps
        DrawRectanglePro(
            (Rectangle){c->position.x, c->position.y, 60, 30},
            (Vector2){30, 15},
            c->rotation,
            c->body_color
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
        float cos_r = cosf(rad);
        float sin_r = sinf(rad);
        
        // Phares avant
        for (int j = 0; j < 2; j++) {
            int lid = c->head_light_indices[j];
            if (lid >= 0) {
                float offset_y = (j == 0) ? -10 : 10;
                lights[lid].position.x = c->position.x + (-25 * cos_r - offset_y * sin_r);
                lights[lid].position.y = c->position.y + (-25 * sin_r + offset_y * cos_r);
                lights[lid].direction = (Vector2){-cos_r, -sin_r};
                lights[lid].angle = c->rotation;
            }
        }
        
        // Feux arrière
        for (int j = 0; j < 2; j++) {
            int lid = c->tail_light_indices[j];
            if (lid >= 0) {
                float offset_y = (j == 0) ? -10 : 10;
                lights[lid].position.x = c->position.x + (25 * cos_r - offset_y * sin_r);
                lights[lid].position.y = c->position.y + (25 * sin_r + offset_y * cos_r);
            }
        }
    }

// Appliquer le masque de nuit par-dessus la scène
	DrawLightMask();
	DrawTextureRec(
	light_mask.texture,
    	(Rectangle){ 0, 0, (float)light_mask.texture.width,
                       -(float)light_mask.texture.height },
    			(Vector2){ 0, 0 },
			WHITE
	);
    
    // Interface
    DrawRectangle(10, 10, 300, 140, (Color){0, 0, 0, 200});
    DrawText("CONTRÔLES LUMIÈRES", 20, 15, 20, WHITE);
    DrawText("[1-6] Sélectionner type | [E] Éco mode | [F] Flicker", 20, 40, 10, GRAY);
    DrawText("[P] Pulse | [O] On/Off | [R] Emergency | [SPACE] JIRAMA cut", 20, 55, 10, GRAY);
    DrawText("[N] Jour/Nuit", 20, 70, 10, GRAY);
    
    // Stats
    int active_lights = 0;
    float total_power = 0;
    for (int i = 0; i < light_count; i++) {
        if (lights[i].intensity > 0) {
            active_lights++;
            total_power += lights[i].power_consumption * lights[i].intensity;
        }
    }
    
    DrawText(TextFormat("Lumières actives: %d/%d", active_lights, light_count), 20, 90, 12, GREEN);
    DrawText(TextFormat("Conso: %.0f W", total_power), 20, 105, 12, YELLOW);
    
    if (jirama_power_outage) {
        DrawText("COUPURE JIRAMA!", 20, 125, 14, RED);
    }
}

int main(void) {
    const int screen_width = 1200;
    const int screen_height = 800;
    
    InitWindow(screen_width, screen_height, "Gestion Lumières Ambiantes - JIRAMA & Co");
    light_mask = LoadRenderTexture(screen_width, screen_height);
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
    int flash_light = CreateLight((Vector2){0, 0}, LIGHT_TYPE_FLASHLIGHT, WHITE, 100, 0.9f);
    lights[flash_light].is_directional = true;
    lights[flash_light].cone_angle = 25.0f;
    
    int selected_type = 0;
    
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        // Contrôles
        if (IsKeyPressed(KEY_ONE)) selected_type = 0;
        if (IsKeyPressed(KEY_TWO)) selected_type = 1;
        if (IsKeyPressed(KEY_THREE)) selected_type = 2;
        if (IsKeyPressed(KEY_FOUR)) selected_type = 3;
        if (IsKeyPressed(KEY_FIVE)) selected_type = 4;
        if (IsKeyPressed(KEY_SIX)) selected_type = 5;
        
        // Mettre à jour lampe torche souris
        lights[flash_light].position = GetMousePosition();
        Vector2 mouse_delta = GetMouseDelta();
        if (Vector2Length(mouse_delta) > 0.1f) {
            lights[flash_light].direction = Vector2Normalize(mouse_delta);
            lights[flash_light].angle = atan2f(mouse_delta.y, mouse_delta.x) * RAD2DEG;
        }
        
        // Actions sur lumières sélectionnées
        if (IsKeyPressed(KEY_O)) {
            for (int i = 0; i < light_count; i++) {
                if (lights[i].type == selected_type) {
                    lights[i].state = (lights[i].state == STATE_OFF) ? STATE_ON : STATE_OFF;
                }
            }
        }
        
        if (IsKeyPressed(KEY_E)) {
            for (int i = 0; i < light_count; i++) {
                if (lights[i].type == selected_type) {
                    lights[i].is_eco_mode = !lights[i].is_eco_mode;
                }
            }
        }
        
        if (IsKeyPressed(KEY_F)) {
            for (int i = 0; i < light_count; i++) {
                if (lights[i].type == selected_type) {
                    lights[i].state = STATE_FLICKERING;
                }
            }
        }
        
        if (IsKeyPressed(KEY_P)) {
            for (int i = 0; i < light_count; i++) {
                if (lights[i].type == selected_type) {
                    lights[i].state = STATE_PULSING;
                }
            }
        }
        
        if (IsKeyPressed(KEY_R)) {
            for (int i = 0; i < light_count; i++) {
                if (lights[i].type == selected_type) {
                    lights[i].state = STATE_EMERGENCY;
                }
            }
        }
        
        if (IsKeyPressed(KEY_SPACE)) {
            jirama_power_outage = !jirama_power_outage;
            if (jirama_power_outage) power_outage_timer = 10;
        }
        
        if (IsKeyPressed(KEY_N)) {
            is_night = !is_night;
        }
        
     // === Déplacement automatique horizontal de la voiture 0 ===
float car_speed = 150.0f; // pixels par seconde
cars[0].position.x += car_speed * dt; // avancer vers la droite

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
    UnloadRenderTexture(light_mask);
    CloseWindow();
    return 0;
}
