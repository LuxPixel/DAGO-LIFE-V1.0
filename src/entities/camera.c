#include "../../includes/dlf.h"

void InitCamera2D(Camera2D *camera, Player p, Screen screen)
{
	camera->target = (Vector2){p.position.x, MAP_HEIGHT - screen.height/2};
	camera->offset = (Vector2){screen.width / 2.0f, screen.height / 2.0f};
	camera->zoom = 1.0f;
}

void UpdateCamera2D(Camera2D *camera, Player p, Screen screen)
{
	int delta_x = p.position.x - camera->target.x;
	if (delta_x < -1 * (DEAD_ZONE_X / 2))
		camera->target.x = p.position.x + (DEAD_ZONE_X / 2);
	else if (delta_x > DEAD_ZONE_X / 2)
		camera->target.x = p.position.x - (DEAD_ZONE_X / 2);
	camera->target.x = Clamp(camera->target.x, screen.width/2, MAP_WIDTH - screen.width/2);
}
