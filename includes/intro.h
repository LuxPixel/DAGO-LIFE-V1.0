#ifndef INTRO_H
#define INTRO_H

#include "dlf.h"

typedef enum {
	PLAYER_WALK,
	GAME_NAME_ZOOM,
	GAME_READY_TO_START,
} IntroState;

typedef struct
{
	IntroState current_substate;
	Texture2D cover_image;
	float player_x;
	float cover_scale;
} Intro;

void InitIntro(Intro *intro);
void UpdateIntro(Intro *intro, t_res *res, t_main_menu *main_menu, float dt);
void DrawIntro(Intro intro, int vw, int vh);
void UnloadIntro(Intro *intro);

#endif