#include "../../includes/dlf.h"

Texture2D LoadTextureFromFile(const char *path)
{
	Image img = LoadImage(path);
	if (img.data == NULL)
	{
		// Fullscreen only : on échoue proprement, pas de crash
		TraceLog(LOG_WARNING, "LoadTextureFromFile : impossible de charger %s", path);
		return (Texture2D){0};
	}
	Texture2D tex = LoadTextureFromImage(img);
	UnloadImage(img);
	return tex;
}
