#include "../../includes/dlf.h"

const char *CheckKeyName(int key)
{
    if (key >= 33 && key <= 126)
    {
        return TextFormat("%c", (char)key);
    }
    switch (key)
    {
    case KEY_LEFT:
        return "LEFT";
    case KEY_RIGHT:
        return "RIGHT";
    case KEY_UP:
        return "UP";
    case KEY_DOWN:
        return "DOWN";
    case KEY_SPACE:
        return "SPACE";
    case KEY_LEFT_CONTROL:
        return "LEFT CTRL";
    case KEY_RIGHT_CONTROL:
        return "RIGHT CTRL";
    case KEY_LEFT_SHIFT:
        return "LEFT SHIFT";
    case KEY_RIGHT_SHIFT:
        return "RIGHT SHIFT";
    default:
        return "undefined";
    }
}