#include "../includes/dlf.h"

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

    // animation marche
    // float offsetY = (p.state == WALK || p.state == RUN) ? sinf(p.anim_timer * 10) * 3 : 0;

    Vector2 pos = p.position;
    // pos.y += offsetY;

    // Ombre
    // DrawEllipse(pos.x, pos.y + base_height / 2 + 10, 25, 6, Fade(BLACK, 0.3f));

    // Corps
    DrawRectangle(pos.x - base_width / 2, pos.y - base_height / 2, base_width, base_height, RED);

//     // Tête
//     DrawCircle(pos.x, pos.y - base_height / 2 - 20, 15, (Color){255,220,180,255});

//     // Yeux
//     DrawCircle(pos.x + p.direction * 5, pos.y - base_height / 2 - 22, 3, BLACK);

//     // Bras
//     DrawRectangle(pos.x - base_width / 2 - 10, pos.y - 20, 10, 40, (Color){255,220,180,255});
//     DrawRectangle(pos.x + base_width / 2, pos.y - 20, 10, 40, (Color){255,220,180,255});

//     // Jambes
//     float leg_offset = (p.state == WALK || p.state == RUN) ? sinf(p.anim_timer * 10) * 10 : 0;
//     DrawRectangle(pos.x - 10, pos.y + base_height / 2 - 10, 8, 40 + leg_offset, DARKBLUE);
//     DrawRectangle(pos.x + 2, pos.y + base_height / 2 - 10, 8, 40 - leg_offset, DARKBLUE);
}


void UpdatePlayer(Player *p, int screen_width)
{
    float dt = GetFrameTime();
    bool moving = false;

    if (IsKeyDown(KEY_RIGHT)) { p->position.x += p->speed * dt; p->direction = 1; moving = true; }
    if (IsKeyDown(KEY_LEFT))  { p->position.x -= p->speed * dt; p->direction = -1; moving = true; }

    // Etat
    if (moving) {
        p->state = WALK;
        p->anim_timer += dt;
    } else {
        p->state = IDLE;
        p->anim_timer = 0;
    }

    // Limite écran
    if (p->position.x < 15) p->position.x = 15;
    if (p->position.x > screen_width - 15) p->position.x = screen_width - 15;
}
