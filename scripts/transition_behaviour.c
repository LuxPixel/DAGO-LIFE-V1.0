#include "../includes/dlf.h"

bool	IsInPassage(float value, float var)
{
	if (var == value)
		return (true);
	return (false);
}

float	AlphaFadingValue(float min, float max, float dt, float factor)
{
	static float	time = -PI / 2;
	float		alpha;
	float		oscillation;
	float		normalized;

	if (dt > 0.1f)
		dt = 0.02f;
	time += factor * dt;
	oscillation = sinf(time);
	normalized = (oscillation + 1.0f) / 2.0f;
	alpha = min + (max - min) * normalized;

	return (alpha);
}
