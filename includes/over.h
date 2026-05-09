#ifndef OVER_H
#define OVER_H

#include "dlf.h"

typedef struct
{
    Texture2D game_over_image;
    Button buttons[2];
    int selected_button;
    int clicked;
    int choice;
} Over;

void InitOver(Over *over);
void UpdateOver(Over *over, Res *res, MainMenu main_menu);
void DrawOver(Over over);
void UnloadOver(Over *over);

#endif