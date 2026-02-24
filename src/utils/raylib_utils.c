#include "../../includes/dlf.h"

// Chargement des images dans le VRAM
Texture2D	LoadTextureFromFile(const char *path) {
	Image		img = LoadImage(path);
	Texture2D	tex = LoadTextureFromImage(img);
	UnloadImage(img);
	return (tex);
}