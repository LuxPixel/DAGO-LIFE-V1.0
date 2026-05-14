#include "../../includes/dlf.h"

void InitLogoScreen(LogoScreen *logo_screen)
{
    logo_screen->alpha = 0.0f;
    logo_screen->lux_company_logo = LoadTextureFromFile("assets/images/lux_company_logo.png");
    logo_screen->raylib_logo = LoadTextureFromFile("assets/images/raylib_logo.png");
    logo_screen->made_text = "Made with";
    logo_screen->made_text_width = MeasureText(logo_screen->made_text, 10);
}
void UpdateLogoScreen(LogoScreen *logo_screen, Res *res, float dt)
{
    if (AlphaFadingValue(0, 1, dt, 2, &logo_screen->alpha))
        res->current_state = INTRO;
}
void DrawLogoScreen(LogoScreen logo_screen)
{
    DrawTextureEx(logo_screen.lux_company_logo, (Vector2){(GetScreenWidth() - (logo_screen.lux_company_logo.width * 0.5f)) / 2, (GetScreenHeight() - (logo_screen.lux_company_logo.height * 0.5f)) / 2}, 0.0f, 0.5f,
                  Fade(WHITE, logo_screen.alpha));
    DrawText(logo_screen.made_text, 10, GetScreenHeight() - logo_screen.raylib_logo.height - 20, 10, Fade(WHITE, logo_screen.alpha));
    DrawTextureEx(logo_screen.raylib_logo, (Vector2) {5, GetScreenHeight() - logo_screen.raylib_logo.height - 10}, 0.0f, 1.0f, Fade(WHITE, logo_screen.alpha));
}
void UnloadLogoScreen(LogoScreen *logo_screen)
{
    UnloadTexture(logo_screen->lux_company_logo);
    UnloadTexture(logo_screen->raylib_logo);
}