#include "../../includes/dlf.h"

void InitOver(Over *over)
{
    over->game_over_image = LoadTextureFromFile("assets/images/game_over.png");

    over->buttons[0] = (Button){(Rectangle){300, 400, 200, 50}, "Hiverina"};
    over->buttons[1] = (Button){(Rectangle){300, 460, 200, 50}, "Hiala"};

    over->selected_button = 0;
    over->clicked = 0;
    over->choice = 0;
}

void UpdateOver(Over *over, t_res *res, t_main_menu main_menu)
{
    ChangeSelect(res->mouse_pos, over->buttons, 2, &over->selected_button);
    if (IsKeyPressed(KEY_DOWN))
        over->selected_button = (over->selected_button + 1) % 2;
    if (IsKeyPressed(KEY_UP))
        over->selected_button = (over->selected_button + 1 + 2) % 2;
    over->clicked = MousePressed(res->mouse_pos, over->buttons, 2);
    if (IsKeyPressed(KEY_ENTER) || over->clicked >= 0)
    {
        over->choice = (over->clicked >= 0) ? over->clicked : over->selected_button;
        if (over->choice == 0)
            res->current_state = GAME_SCREEN;
        else
        {
            /* Retour au menu principal plutôt que quitter */
            InitMainMenu(&main_menu);
            res->current_state = MAIN_MENU;
        }
    }
}

void DrawOver(Over over)
{
    DrawTexture(over.game_over_image, 0, 0, WHITE);
    for (int i = 0; i < 2; i++)
    {
        DrawRectangleRounded(over.buttons[i].rect, 0.60, 12,
                             (i == over.selected_button) ? (Color){80, 80, 80,
                                                                   255}
                                                         : (Color){130, 130, 130, 255});
        if (i == over.selected_button)
            DrawRectangleRoundedLinesEx(over.buttons[i].rect, 0.60, 12, 5,
                                        GOLD);
        DrawText(over.buttons[i].text, over.buttons[i].rect.x + 40,
                 over.buttons[i].rect.y + 15, 20, WHITE);
    }
}

void UnloadOver(Over *over)
{
	UnloadTexture(over->game_over_image);
}
