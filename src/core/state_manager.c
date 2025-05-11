// Structure de l'état de jeu (Intro, Gameplay, ...)

# include "../../includes/header.h"

GameState	currentState = STATE_LOGO_SCREEN;
float		introTimer = 0.0f; // La durée d'affichage du Logo

void	State_Check(){
	switch (currentState) {
		case STATE_LOGO_SCREEN:
			// Affichage de l'animation du logo <LUX COMPANY>
			introTimer += GetFrameTime();
            Draw_Logo();

			if (introTimer > 10.0f)
				currentState = STATE_STORY;
			break;
		case STATE_STORY:
			// Affichage de l'histoire du début
			Draw_Story();
			break;
		case STATE_HOME:
			// AFfichage du menu
			break;
		case STATE_PAUSE_MENU:
			// affichage du menu pause
			break;
		case STATE_GAMEPLAY:
			// affichage du gameplay
			break;
	}
}
