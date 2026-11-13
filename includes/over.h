#ifndef OVER_H
#define OVER_H

#include "dlf.h"

typedef struct {
    Texture2D over_image;
    Rectangle src;
    Rectangle dest;
    Button buttons[2];
    int selected_button;
    int clicked;
    int choice;
} Over;

void InitOver(Over *over, Res *res);
void UpdateOver(Over *over, Res *res, MainMenu *main_menu);
void DrawOver(Over *over, const Res *res);
void UnloadOver(Over *over);

#endif