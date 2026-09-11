#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>

#define JUMP_SPEED 4

void	movement(Vector2 *pos, int *move_y, bool *is_jumping)
{
	if (*move_y <= 50)
	{
		if (*move_y < 0)
		{
			pos->y -= (JUMP_SPEED);
		}
		else
			pos->y += (JUMP_SPEED);
		(*move_y)+=JUMP_SPEED;
	}
	else
		*is_jumping = false;
}

void	jump(Vector2 *pos, bool *is_jumping)
{
	static int	move_y = 50; // hauteur du saut

	if (*is_jumping == false && IsKeyPressed(KEY_SPACE))
	{
		*is_jumping = true;
		move_y = -50;
	}
	if (*is_jumping == true)
		movement(pos, &move_y, is_jumping);
}

int main(void)
{
	Vector2	win = {500, 800};
	Vector2	pos = {win.x /  2, win.y / 2};
	int		line_end = pos.y + 51;
	bool	is_jumping = false;
	float	dt = GetFrameTime();

	InitWindow(win.x, win.y, "Jump");
	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		printf("pos->y = %f\n", pos.y);
		ClearBackground(BLACK);
		BeginDrawing();
		DrawRectangle(pos.x, pos.y, 50, 50, BLUE);
		DrawLine(0, line_end, win.x, line_end, WHITE);
		jump(&pos, &is_jumping);
		EndDrawing();
	}
}
