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
	
	float half_w = screen.width / 2.0f;
	float min_x  = half_w;
	float max_x  = MAP_WIDTH - half_w;
	if (min_x > max_x) min_x = max_x = MAP_WIDTH / 2.0f; // map plus petite que l'écran
	camera->target.x = Clamp(camera->target.x, min_x, max_x);
}
