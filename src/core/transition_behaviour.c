#include "../../includes/dlf.h"

bool	AlphaFadingValue(float min, float max, float dt, float factor, float *alpha)
{
	static float	time = -PI / 2;
	static bool	passed_to_max = false;
	float		oscillation;
	float		normalized;

	if (dt > 0.1f)
		dt = 0.02f;
	time += factor * dt;
	oscillation = sinf(time);
	normalized = (oscillation + 1.0f) * 0.5f;
	*alpha = min + (max - min) * normalized;
	if (*alpha >= max - 0.01f || passed_to_max)
		passed_to_max = true;
	if (*alpha <= min + 0.01f && passed_to_max)
	{
		passed_to_max = false;
		return (true);
	}
	return (false);
}
