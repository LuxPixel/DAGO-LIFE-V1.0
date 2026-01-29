#include "../includes/dlf.h"

float   GetAlphaFadeIn(float dt)
{
    float value;

    value = 0.0f;
    if (value < 1.0f)
        value += 0.1f * dt;
    return (value);
}