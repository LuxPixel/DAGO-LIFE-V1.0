#ifndef LOGO_SCREEN_H
#define LOGO_SCREEN_H

#include "dlf.h"

typedef struct
{
    float alpha;
    Texture2D lux_company_logo;
    Texture2D raylib_logo;
    char *made_text;
    int made_text_width;
} LogoScreen;

void InitLogoScreen(LogoScreen *logo_screen);
void UpdateLogoScreen(LogoScreen *logo_screen, Res *res, float dt);
void DrawLogoScreen(LogoScreen logo_screen);
void UnloadLogoScreen(LogoScreen *logo_screen);

#endif