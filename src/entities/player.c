#include "../../includes/dlf.h"

void InitPlayer(Player *p, Screen screen)
{
	(void)screen;
    p->position = (Vector2){MAP_WIDTH / 2, MAP_HEIGHT*0.8};
    p->state = IDLE;
    p->direction = 1;
    p->anim_timer = 0;
    p->anim_period = 0.15f;
}

void UpdatePlayer(Player *p, Settings settings, float dt)
{
    bool moving = false;

    if (IsKeyDown(settings.right_touch) && p->position.x < MAP_WIDTH - PLAYER_BASE_WIDTH / 2)
    {
		if (IsKeyDown(KEY_LEFT_SHIFT)) p->position.x += PLAYER_RUN_SPEED * dt;
        else p->position.x += PLAYER_WALK_SPEED * dt;
        p->direction = 1;
        moving = true;
    }
    if (IsKeyDown(settings.left_touch) && p->position.x > PLAYER_BASE_WIDTH / 2)
    {
		if (IsKeyDown(KEY_LEFT_SHIFT)) p->position.x -= PLAYER_RUN_SPEED * dt;
        else p->position.x -= PLAYER_WALK_SPEED * dt;
        p->direction = -1;
        moving = true;
    }

    if (moving)
    {
		if (IsKeyDown(KEY_LEFT_SHIFT)) p->state = RUN;
        else p->state = WALK;
        p->anim_timer += dt;
    }
    else
    {
        p->state = IDLE;
        p->anim_timer = 0;
    }
}

void DrawPlayer(Player p)
{

    DrawRectangle(p.position.x - PLAYER_BASE_WIDTH / 2,
					p.position.y - PLAYER_BASE_HEIGHT / 2,
					PLAYER_BASE_WIDTH, PLAYER_BASE_HEIGHT, RED);
	if (p.direction == 1)
    	DrawRectangle(p.position.x + 5, p.position.y - PLAYER_BASE_HEIGHT / 3, 10, 5, BLACK);
	else if (p.direction == -1)
    	DrawRectangle(p.position.x - 15, p.position.y - PLAYER_BASE_HEIGHT / 3, 10, 5, BLACK);
}
