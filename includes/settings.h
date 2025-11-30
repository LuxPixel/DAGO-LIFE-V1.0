#ifndef SETTINGS_H
# define SETTINGS_H

#include "raylib.h"
#include <stdio.h>
#include <string.h>

#define CHEMIN_POLICE "assets/fonts/Montserrat-Bold.ttf"
#define CHEMIN_CFG    "parametres.cfg"

typedef struct {
    Color bg;
    Color panel;
    Color button;
    Color button_hover;
    Color text;
    Color accent;
    Color shadow;
} Theme;

typedef struct {
    float volume;
    int resolution_id;
    int left_touch;
    int right_touch;
} Settings;



#endif // !SETTINGS_H

