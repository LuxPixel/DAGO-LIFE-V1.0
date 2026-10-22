#include "../../includes/dlf.h"

// Initialize a single NPC
void InitNPC(NPC *npc, Vector2 pos, Vector2 size, Color color,
             Rectangle bounds) {
  npc->position = pos;
  npc->size = size;
  npc->direction = NPC_DIR_IDLE;
  npc->speed = NPC_DEFAULT_SPEED;
  npc->move_timer = 0.0f;
  npc->change_interval = 1.5f;
  npc->color = color;
  npc->bounds = bounds;
  npc->active = true;
}

// Initialize all NPCs across the map
void InitNPCManager(NPCManager *manager) {
  manager->count = 0;

  // NPCs
  Color npc_colors[] = {BLUE, ORANGE, PURPLE, LIME, GOLD, SKYBLUE, PINK, BEIGE};
  int total_colors = sizeof(npc_colors) / sizeof(npc_colors[0]);

  //Global walkable zone on the road
  float road_top = (float)(MAP_HEIGHT * 0.81);
  float road_bottom = (float)(MAP_HEIGHT * 0.95);
  float road_height = road_bottom - road_top;

  // Player center position as reference
  float center_x = (float)(MAP_WIDTH / 2);

  // Offsets de placement par rapport au centre 
  float spawn_offsets[] = {-400.0f, -200.0f, -80.0f, 120.0f,
                           300.0f,  600.0f,  900.0f, -700.0f};
  int total_spawns = sizeof(spawn_offsets) / sizeof(spawn_offsets[0]);

  for (int i = 0; i < total_spawns && manager->count < MAX_NPCS; i++) {
    float spawn_x = center_x + spawn_offsets[i];
    float spawn_y = road_top + (float)((i % 3 + 1) * (road_height / 4.0f));

    //Dedicated patrol zone for each NPC
    Rectangle npc_bounds = {spawn_x - 350.0f, road_top, 700.0f, road_height};

    if (npc_bounds.x < 50.0f)
      npc_bounds.x = 50.0f;
    if (npc_bounds.x + npc_bounds.width > MAP_WIDTH - 50.0f)
      npc_bounds.width = (MAP_WIDTH - 50.0f) - npc_bounds.x;

    Vector2 initial_pos = {spawn_x, spawn_y};
    Vector2 npc_size = {NPC_DEFAULT_SIZE, NPC_DEFAULT_SIZE};
    Color assigned_color = npc_colors[i % total_colors];

    InitNPC(&manager->npcs[manager->count], initial_pos, npc_size,
            assigned_color, npc_bounds);

   
    manager->npcs[manager->count].speed =
        NPC_DEFAULT_SPEED + (float)((i % 4) * 15);
    manager->npcs[manager->count].change_interval = 1.0f + (float)(i % 3);
    manager->npcs[manager->count].direction = (NPCDirection)(i % 4);

    manager->count++;
  }
}

// Updates NPC movement 
void UpdateNPC(NPC *npc, float dt) {
  if (!npc->active)
    return;

  npc->move_timer += dt;

  // Periodic action change 
  if (npc->move_timer >= npc->change_interval) {
    npc->move_timer = 0.0f;
    // Next random interval between 1.0s and 3.5s
    npc->change_interval = 1.0f + ((float)(rand() % 25) / 10.0f);

    // Choix aleatoire de direction :
    // 0: Droite (Mandroso), 1: Gauche (Mihemotra), 2: Haut (Miakatra), 3: Bas
    // (Midina), 4: Pause (Mijanona)
    int random_dir = rand() % 5;
    npc->direction = (NPCDirection)random_dir;
  }

  Vector2 next_pos = npc->position;
  float step_distance = npc->speed * dt;

  switch (npc->direction) {
  case NPC_DIR_RIGHT: 
    next_pos.x += step_distance;
    break;
  case NPC_DIR_LEFT: 
    next_pos.x -= step_distance;
    break;
  case NPC_DIR_UP:     next_pos.y -= step_distance;
    break;
  case NPC_DIR_DOWN:   next_pos.y += step_distance;
    break;
  case NPC_DIR_IDLE:   default:
    break;
  }

  // Patrol bounds collision
  float half_width = npc->size.x / 2.0f;
  float half_height = npc->size.y / 2.0f;

  if (next_pos.x - half_width < npc->bounds.x) {
    next_pos.x = npc->bounds.x + half_width;
    npc->direction = NPC_DIR_RIGHT; 
  } else if (next_pos.x + half_width > npc->bounds.x + npc->bounds.width) {
    next_pos.x = npc->bounds.x + npc->bounds.width - half_width;
    npc->direction = NPC_DIR_LEFT; 
  }

  if (next_pos.y - half_height < npc->bounds.y) {
    next_pos.y = npc->bounds.y + half_height;
    npc->direction = NPC_DIR_DOWN;
  } else if (next_pos.y + half_height > npc->bounds.y + npc->bounds.height) {
    next_pos.y = npc->bounds.y + npc->bounds.height - half_height;
    npc->direction = NPC_DIR_UP; 
  }

  npc->position = next_pos;
}
// Update all NPCs
void UpdateNPCManager(NPCManager *manager, float dt) {
  for (int i = 0; i < manager->count; i++) {
    UpdateNPC(&manager->npcs[i], dt);
  }
}

void DrawNPC(const NPC *npc) {
  if (!npc->active)
    return;

  int pos_x = (int)(npc->position.x - npc->size.x / 2.0f);
  int pos_y = (int)(npc->position.y - npc->size.y / 2.0f);
  int width = (int)npc->size.x;
  int height = (int)npc->size.y;

  DrawRectangle(pos_x, pos_y, width, height, npc->color);

  
  DrawRectangleLines(pos_x, pos_y, width, height, BLACK);


  int eye_size = 4;
  int eye_x = (int)npc->position.x - eye_size / 2;
  int eye_y = (int)npc->position.y - eye_size / 2;

  switch (npc->direction) {
  case NPC_DIR_RIGHT:
    eye_x += (int)(npc->size.x / 4.0f);
    break;
  case NPC_DIR_LEFT:
    eye_x -= (int)(npc->size.x / 4.0f);
    break;
  case NPC_DIR_UP:
    eye_y -= (int)(npc->size.y / 4.0f);
    break;
  case NPC_DIR_DOWN:
    eye_y += (int)(npc->size.y / 4.0f);
    break;
  case NPC_DIR_IDLE:
  default:
    break;
  }

  DrawRectangle(eye_x, eye_y, eye_size, eye_size, WHITE);
  DrawRectangle(eye_x + 1, eye_y + 1, eye_size - 2, eye_size - 2, BLACK);
}

// Draw all NPCs
void DrawNPCManager(const NPCManager *manager) {
  for (int i = 0; i < manager->count; i++) {
    DrawNPC(&manager->npcs[i]);
  }
}
