#include "../../includes/dlf.h"

void InitPlayer(Player *p, int screen_width, int screen_height)
{
    p->position = (Vector2){screen_width / 2, screen_height * 0.75};
    p->state = IDLE;
    p->speed = 200;
    p->direction = 1;
    p->anim_timer = 0;
    p->anim_period = 0.15f;
}

void DrawPlayer(Player p)
{
    float base_height = 80;
    float base_width = 30;

    DrawRectangle(p.position.x - base_width / 2, p.position.y - base_height / 2, base_width, base_height, RED);
}

void UpdatePlayer(Player *p, int screen_width, Settings settings)
{
    float dt = GetFrameTime();
    bool moving = false;

    // Utilisation des touches personnalisées (Using custom keys)
    if (IsKeyDown(settings.right_touch))
    {
        p->position.x += p->speed * dt;
        p->direction = 1;
        moving = true;
    }
    if (IsKeyDown(settings.left_touch))
    {
        p->position.x -= p->speed * dt;
        p->direction = -1;
        moving = true;
    }

    // Etat
    if (moving)
    {
        p->state = WALK;
        p->anim_timer += dt;
    }
    else
    {
        p->state = IDLE;
        p->anim_timer = 0;
    }
    (void)screen_width;
    // Limite écran
    /* DesactivE la limite Ecran*/
    // if (p->position.x < 15)
        // p->position.x = 15;
    // if (p->position.x > screen_width - 15)
        // p->position.x = screen_width - 15;
}
