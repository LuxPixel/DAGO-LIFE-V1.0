#include "raylib.h"
#include "stdlib.h"

typedef enum
{
	CLOSE,
	BUY,
	SELL,
	TALK
}					state_pannel;

typedef struct pannel
{
	char			*choice;
	Color			color;
	Rectangle		rectangle;
	state_pannel	state;
	struct pannel	*next;

}					pannel_dlf;

void close_pannel(pannel_dlf *pannel)
{
	pannel_dlf *current;

	current = pannel;
	while (current->next)
	{
		free(current);
		current = current->next;
	}
	free(current);
}

pannel_dlf	*create_pannel(void)
{
	pannel_dlf	*new;

	Rectangle rectangle = {300, 75, 200, 80};
	new = malloc(sizeof(pannel_dlf));
	new->choice = malloc(sizeof(char) * 10);
	char *choice = "acheter";
	new->choice = choice;
	new->color = BLUE;
	new->state = BUY;
	new->rectangle = rectangle;
	new->next = malloc(sizeof(pannel_dlf));
	choice = "vendre";
	new->next->choice = choice;
	new->next->color = BLUE;
	new->next->state = SELL;
	rectangle.y += 100;
	new->next->rectangle =  rectangle;
	new->next->next = malloc(sizeof(pannel_dlf));
	choice = "discuter";
	new->next->next->choice = choice;
	new->next->next->color = BLUE;
	new->next->next->state = TALK;
	rectangle.y += 100;
	new->next->next->rectangle = rectangle;
	new->next->next->next = malloc(sizeof(pannel_dlf));
	choice = "fermer";
	new->next->next->next->choice = choice;
	new->next->next->next->color = BLUE;
	new->next->next->next->state = CLOSE;
	rectangle.y += 100;
	new->next->next->next->rectangle = rectangle;
	new->next->next->next->next = NULL;
	return (new);
}

state_pannel	drawPannel(void)
{
	pannel_dlf	*pannel;
	int			fontSize;

	Vector2 mouse_point = {0.0f, 0.0f};
	fontSize = 30;
	pannel = create_pannel();
	
	Rectangle bg_pannel =  {100, 50, 600, 450};
	DrawRectangleRec(bg_pannel, ORANGE);
	for (pannel_dlf *current = pannel; current != NULL; current = current->next)
	{

		int text_lenght = MeasureText(current->choice, 30);
		int textX = current->rectangle.x + (current->rectangle.width / 2) - (text_lenght / 2);
		int	textY = current->rectangle.y + (current->rectangle.height / 2) - (fontSize / 2);
		DrawRectangleRec(current->rectangle, current->color);
		DrawText(current->choice, textX, textY, fontSize, WHITE);
		mouse_point = GetMousePosition();
		if (CheckCollisionPointRec(mouse_point, current->rectangle))
		{
			Color on_hover = { 0, 50, 241, 255 };
			current->color = on_hover;
			DrawRectangleRec(current->rectangle, current->color);
			DrawText(current->choice, textX, textY, fontSize, WHITE);
			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			{
				switch (current->state)
				{
					case BUY:
						return(BUY);
					case SELL:
						return(SELL);
					case TALK:
						return(TALK);
					case CLOSE:
						return(CLOSE);
					default:
						break;
				}
			}
		}
	}
	close_pannel(pannel);
}

int	main(void)
{
	InitWindow(800, 600, "pannel");
	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);

		Rectangle click_here = {200, 100, 300, 200};

		state_pannel state_pannel = drawPannel();
		switch (state_pannel)
		{
			case BUY:
				DrawText("fonction buy en attente",200, 20, 30, RED);
				break;
			case SELL:
				DrawText("fonction sell en attente",200, 20, 30, RED);
				break;
			case TALK:
				DrawText("fonction talk en attente",200, 20, 30, RED);
				break;
			case CLOSE:
				DrawText("fonction close en attente",200, 20, 30, RED);
				break;
			default:
				break;
		}
		EndDrawing();
	}
	CloseWindow();
	return (0);
}
