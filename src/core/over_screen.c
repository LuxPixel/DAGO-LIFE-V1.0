#include "../../includes/dlf.h"

void InitOver(Over *over, Res *res)
{
    over->over_image = LoadTextureFromFile("assets/images/game_over.png");
    over->src = (Rectangle){0.0f, 0.0f,
                            (float)over->over_image.width,
                            (float)over->over_image.height};
    over->dest = (Rectangle){0.0f, 0.0f,
                             (float)res->screen.width,
                             (float)res->screen.height};

    int bw = 200, bh = 50;
    int cx = res->screen.width  / 2 - bw / 2;
    int cy = res->screen.height / 2 - bh;
    over->buttons[0] = (Button){(Rectangle){(float)cx, (float)cy,          (float)bw, (float)bh}, "Hiverina"};
    over->buttons[1] = (Button){(Rectangle){(float)cx, (float)(cy + bh + 10),(float)bw, (float)bh}, "Hiala"};

    over->selected_button = 0;
    over->clicked = 0;
    over->choice  = 0;
}

void UpdateOver(Over *over, Res *res, MainMenu *main_menu)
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
        if (over->choice == 1)
        {
            InitMainMenu(main_menu);
            res->current_state = MAIN_MENU;
        }
    }
}

void DrawOver(Over *over, const Res *res)
{
    (void)res;
    DrawTexturePro(over->over_image, over->src, over->dest,
                   (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    for (int i = 0; i < 2; i++)
    {
        DrawRectangleRounded(over->buttons[i].rect, 0.60, 12,
                             (i == over->selected_button)
                                 ? (Color){80, 80, 80, 255}
                                 : (Color){130, 130, 130, 255});
        if (i == over->selected_button)
            DrawRectangleRoundedLinesEx(over->buttons[i].rect, 0.60, 12, 5, GOLD);
        DrawText(over->buttons[i].text,
                 over->buttons[i].rect.x + 40,
                 over->buttons[i].rect.y + 15,
                 20, WHITE);
    }
}

void UnloadOver(Over *over)
{
    UnloadTexture(over->over_image);
}