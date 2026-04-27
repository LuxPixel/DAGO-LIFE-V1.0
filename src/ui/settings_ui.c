#include "../../includes/dlf.h"

void DrawButton(Rectangle r, const char *text, bool survol, t_themes theme)
{
    Color c = survol ? theme.button_hover : theme.button;
    DrawRectangleRounded((Rectangle){r.x + 3, r.y + 3, r.width, r.height}, 0.15f, 6, theme.shadow);
    DrawRectangleRounded(r, 0.15f, 6, c);

    Vector2 text_size = MeasureTextEx(theme.font, text, 22, 1);
    float pos_x = r.x + (r.width - text_size.x) / 2.0f;
    float pos_y = r.y + (r.height - text_size.y) / 2.0f + 1.0f;
    DrawTextEx(theme.font, text, (Vector2){pos_x, pos_y}, 22, 1, theme.text);
}

void DrawCursor(Rectangle bar, float value, t_themes theme)
{
    DrawRectangleRounded(bar, 1.0f, 6, (Color){60, 60, 60, 230});
    DrawRectangleRounded((Rectangle){bar.x, bar.y, bar.width * value, bar.height},
                         1.0f, 6, Fade(theme.accent, 0.80f));
    float px = bar.x + value * (bar.width - 16);
    DrawCircle(px + 8, bar.y + bar.height / 2, bar.height / 2 + 3, theme.accent);
}
