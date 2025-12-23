#include "../includes/dlf.h"

// Centrer la position des textes suivant la position X
int	CenterTextPositionX(const char *text, int font_size, int screen_width) {
	return ((screen_width - MeasureText(text, font_size)) / 2);
}

// Centrer la position des textes suivant la position X
int	CenterTextPositionY(const char *text, int font_size, int screen_height) {
	return ((screen_height - (font_size / 2)));
}