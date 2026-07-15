#include "../../includes/dlf.h"

void InitCamera2D(Camera2D *camera, Player p, Screen screen)
{
	camera->target = (Vector2){p.position.x, MAP_HEIGHT - screen.height/2};
	camera->offset = (Vector2){screen.width / 2.0f, screen.height / 2.0f};
	camera->zoom = 1.0f;
}

void UpdateCamera2D(Camera2D *camera, Player p, Screen screen)
{
	printf("%0.2f, %0.f\n", camera->target.x, camera->target.y);
	if (camera->target.x < screen.width/2 - DEAD_ZONE_X/2 && camera->target.x > screen.width/2 + DEAD_ZONE_X/2)
		camera->target = (Vector2){screen.width/2, MAP_HEIGHT - screen.height/2};
	else
		camera->target = (Vector2){p.position.x, MAP_HEIGHT - screen.height/2};
	camera->offset = (Vector2){screen.width / 2.0f, screen.height / 2.0f};
	camera->zoom = 1.0f;
}
