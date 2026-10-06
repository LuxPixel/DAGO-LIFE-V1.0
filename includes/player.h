#ifndef PLAYER_H
#define PLAYER_H

#define PLAYER_BASE_WIDTH 20
#define PLAYER_BASE_HEIGHT 60

#define PLAYER_WALK_SPEED 150
#define PLAYER_RUN_SPEED 250

typedef enum
{
	IDLE,
	WALK,
	RUN
} PlayerState;

typedef struct
{
	Vector2 position;
	PlayerState state;
	int direction;
	float anim_timer;
	float anim_period;
} Player;

void InitPlayer(Player *p, Screen screen);
void UpdatePlayer(Player *p, Settings settings, float dt);
void DrawPlayer(Player p);

#endif
