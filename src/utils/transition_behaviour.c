#include "../../includes/dlf.h"

// --- Version réentrante : état explicite ---
// Utilise un t_alpha_fader pour chaque animation indépendante.
// (défini dans dlf.h ou ici si tu préfères, mais mieux dans dlf.h)

bool AlphaFadingValueEx(float min, float max, float dt, float factor,
                        t_alpha_fader *fader, float *alpha)
{
    float oscillation;
    float normalized;

    if (dt > 0.1f) dt = 0.02f;

    fader->time += factor * dt;
    oscillation = sinf(fader->time);
    normalized = (oscillation + 1.0f) * 0.5f;
    *alpha = min + (max - min) * normalized;

    if (*alpha >= max - 0.01f || fader->passed_to_max)
        fader->passed_to_max = true;

    if (*alpha <= min + 0.01f && fader->passed_to_max)
    {
        fader->passed_to_max = false;
        return true;
    }
    return false;
}

// --- Wrapper compat : ancienne signature, état global (mono-instance) ---
// À garder seulement si tu n'as qu'un seul écran qui l'utilise (logoScreen).
bool AlphaFadingValue(float min, float max, float dt, float factor, float *alpha)
{
    static t_alpha_fader fader = { .time = -PI / 2, .passed_to_max = false };
    return AlphaFadingValueEx(min, max, dt, factor, &fader, alpha);
}