#include "../../includes/dlf.h"

int CenterTextPositionX(const char *text, int font_size, int screen_width)
{
	return ((screen_width - MeasureText(text, font_size)) / 2);
}

int CenterTextPositionY(int font_size, int screen_height)
{
	return ((screen_height - font_size) / 2);
}