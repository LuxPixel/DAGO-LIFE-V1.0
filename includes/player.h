#ifndef PLAYER_H
#define PLAYER_H

typedef enum
{
	IDLE,
	WALK,
	RUN
} PlayerState;

typedef struct
{
	Vector2 position;
	Vector2 global_pos;
	PlayerState state;
	float speed;
	int direction;
	float anim_timer;
	float anim_period;
} Player;

void InitPlayer(Player *p, Screen screen);
void UpdatePlayer(Player *p, Settings settings, float dt);
void DrawPlayer(Player p);

#endif
