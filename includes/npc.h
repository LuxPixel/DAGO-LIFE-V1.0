#ifndef NPC_H
#define NPC_H

#include "raylib.h"

#define NPC_DEFAULT_SIZE 24.0f

#define NPC_DEFAULT_SPEED 70.0f

#define MAX_NPCS 12

// Enumeration des directions de deplacement 
typedef enum {
  NPC_DIR_RIGHT,
  NPC_DIR_LEFT,
  NPC_DIR_UP,
  NPC_DIR_DOWN,
  NPC_DIR_IDLE
} NPCDirection;

// Structure representant un Personnage Non Joueur 
// NPC
typedef struct {
  Vector2 position; 
  Vector2 size; 
  NPCDirection direction; 
  float speed;            
  float move_timer; 
              
  float change_interval; 
                         
  Color color;           
  Rectangle bounds; 
  bool active;      
} NPC;

// Structure de gestion d'un groupe de PNJ 
typedef struct {
  NPC npcs[MAX_NPCS]; 
  int count;         
} NPCManager;

// Initialise un PNJ individuel 
void InitNPC(NPC *npc, Vector2 pos, Vector2 size, Color color,
             Rectangle bounds);

// Initialise l'ensemble des PNJ 
void InitNPCManager(NPCManager *manager);

// Met a jour l'etat et le deplacement d'un PNJ
void UpdateNPC(NPC *npc, float dt);

// Met a jour tous les PNJ 
void UpdateNPCManager(NPCManager *manager, float dt);

// Dessine un PNJ a l'ecran 
void DrawNPC(const NPC *npc);

// Dessine tous les PNJ 
void DrawNPCManager(const NPCManager *manager);

#endif
