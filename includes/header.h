#ifndef HEADER_H
#define HEADER_H

#include <raylib.h>
#include "raygui.h"

typedef enum GameState {
	STATE_LOGO_SCREEN,
	STATE_STORY,
	STATE_HOME,
	STATE_PAUSE_MENU,
	STATE_GAMEPLAY
} GameState;

void    Game_Loop();
void    Window_Initialization();
void    State_Check();
void    Draw_Logo();
void	Draw_Story();

#endif
