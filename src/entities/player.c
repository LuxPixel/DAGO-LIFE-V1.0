#include "../../includes/dlf.h"

void InitPlayer(Player *p, Screen screen)
{
	(void)screen;
    p->position = (Vector2){MAP_WIDTH / 2, MAP_HEIGHT*0.8};
    p->state = IDLE;
    p->direction = 1;
    p->anim_timer = 0;
    p->anim_period = 0.15f;

    p->velocity_y = 0.0f;
    p->is_jumping = false;
    p->on_ground = true;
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
    else if (p->is_jumping)
    {
        p->state = JUMP;
        p->anim_timer += dt;
    }
    else
    {
        p->state = IDLE;
        p->anim_timer = 0;
    }

    if (p->on_ground && IsKeyPressed(KEY_SPACE)) {
        p->velocity_y = -PLAYER_JUMP_SPEED;
        p->is_jumping = true;
        p->on_ground  = false;
    }

    if (p->on_ground && IsKeyPressed(KEY_SPACE)) {
        p->velocity_y = -PLAYER_JUMP_SPEED;
        p->is_jumping = true;
        p->on_ground  = false;
    }

    if (p->is_jumping) {
        p->velocity_y += PLAYER_GRAVITY * dt;
        p->position.y += p->velocity_y * dt;

        // Retour au sol (sol = MAP_HEIGHT * 0.8)
        float ground_y = MAP_HEIGHT * 0.8f;
        if (p->position.y >= ground_y) {
            p->position.y = ground_y;
            p->velocity_y = 0.0f;
            p->is_jumping = false;
            p->on_ground  = true;
        }
    }
}

void DrawPlayer(Player p)
{
    float ground_y = MAP_HEIGHT * 0.8f;
    float height_ratio = 1.0f - (ground_y - p.position.y) / 200.0f;
    if (height_ratio < 0.3f) height_ratio = 0.3f;

    DrawEllipse(p.position.x, ground_y + PLAYER_BASE_HEIGHT / 2,
                15 * height_ratio, 5 * height_ratio,
                Fade(BLACK, 0.3f * height_ratio));

    DrawRectangle(p.position.x - PLAYER_BASE_WIDTH / 2,
					p.position.y - PLAYER_BASE_HEIGHT / 2,
					PLAYER_BASE_WIDTH, PLAYER_BASE_HEIGHT, RED);
	if (p.direction == 1)
    	DrawRectangle(p.position.x + 5, p.position.y - PLAYER_BASE_HEIGHT / 3, 10, 5, BLACK);
	else if (p.direction == -1)
    	DrawRectangle(p.position.x - 15, p.position.y - PLAYER_BASE_HEIGHT / 3, 10, 5, BLACK);
}
