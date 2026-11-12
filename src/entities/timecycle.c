#include "../../includes/dlf.h"

static const t_sky_keyframe SKY_KEYS[] = {
    // heure  top (zénith)            horizon                  tint soleil              intens  ambient
    { 0.0f,  {  5,  8, 25, 255}, { 12, 18, 45, 255}, { 180, 200, 255, 255}, 0.15f, 0.10f }, // minuit
    { 4.5f,  {  8, 10, 30, 255}, { 25, 30, 60, 255}, { 200, 210, 240, 255}, 0.20f, 0.15f }, // aube naissante
    { 6.0f,  { 60, 70,130, 255}, {240,130, 90, 255}, { 255, 180, 120, 255}, 0.70f, 0.45f }, // lever
    { 8.0f,  { 90,150,220, 255}, {200,225,245, 255}, { 255, 245, 220, 255}, 0.90f, 0.85f }, // matin
    {12.0f,  { 70,140,230, 255}, {170,210,245, 255}, { 255, 255, 240, 255}, 1.00f, 1.00f }, // midi
    {17.0f,  { 90,150,220, 255}, {230,200,160, 255}, { 255, 230, 180, 255}, 0.90f, 0.85f }, // fin aprem
    {18.5f,  { 60, 70,140, 255}, {255,120, 60, 255}, { 255, 140,  70, 255}, 0.75f, 0.50f }, // coucher
    {20.0f,  { 20, 25, 70, 255}, {120, 50, 80, 255}, { 220, 120, 100, 255}, 0.35f, 0.25f }, // crépuscule
    {22.0f,  {  5,  8, 25, 255}, { 20, 25, 55, 255}, { 180, 200, 255, 255}, 0.15f, 0.10f }, // nuit
};
#define SKY_KEY_COUNT (sizeof(SKY_KEYS) / sizeof(SKY_KEYS[0]))

static float smoothstep(float t)
{
    return t * t * (3.0f - 2.0f * t);   // ease-in-out cubique doux
}

// Renvoie les paramètres interpolés du ciel à une heure donnée
static t_sky_keyframe GetSkyAt(float hour)
{
    if (hour < SKY_KEYS[0].hour || hour >= SKY_KEYS[SKY_KEY_COUNT - 1].hour)
        return SKY_KEYS[SKY_KEY_COUNT - 1]; // wrap nuit

    for (size_t i = 0; i < SKY_KEY_COUNT - 1; i++)
    {
        const t_sky_keyframe *k0 = &SKY_KEYS[i];
        const t_sky_keyframe *k1 = &SKY_KEYS[i + 1];
        if (hour >= k0->hour && hour <= k1->hour)
        {
            float span = k1->hour - k0->hour;
            float t = smoothstep((hour - k0->hour) / span);
            t_sky_keyframe out;
            out.hour          = hour;
            out.top           = ColorLerp(k0->top,     k1->top,     t);
            out.horizon       = ColorLerp(k0->horizon, k1->horizon, t);
            out.sun_tint      = ColorLerp(k0->sun_tint,k1->sun_tint,t);
            out.sun_intensity = k0->sun_intensity + (k1->sun_intensity - k0->sun_intensity) * t;
            out.ambient       = k0->ambient       + (k1->ambient       - k0->ambient)       * t;
            return out;
        }
    }
    return SKY_KEYS[0];
}

static void DrawStars(Screen screen, float night_factor)
{
    if (night_factor <= 0.01f) return;
    unsigned int seed = 1337;              // seed fixe = ciel stable
    const int star_count = 200;
    for (int i = 0; i < star_count; i++)
    {
        // PRNG déterministe (xorshift)
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        float x = (float)(seed % screen.width);
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        float y = (float)(seed % (int)(screen.height * 0.7f));
        unsigned char alpha = (unsigned char)(255 * night_factor);
        DrawPixelV((Vector2){x, y}, (Color){255, 255, 240, alpha});
    }
}

void InitTime(t_time *times, t_sun *sun, Screen screen)
{
	time(&times->nonformated_time);
	times->time_info = localtime(&times->nonformated_time);
	times->secondes = times->time_info->tm_sec;
	times->minutes = times->time_info->tm_min;
	times->hours = times->time_info->tm_hour;
	times->time = 0.0f;

	sun->radius = (screen.width * 0.70f) > (screen.height * 0.90f) ? screen.height * 0.90f : screen.width * 0.70f;
	sun->center = (Vector2){screen.width / 2, screen.height};
	sun->angle = 0.0f;
}

void UpdateTime(t_time *time, float dt)
{
	time->secondes += TIME_SPEED * dt;
	if (time->secondes >= 60)
	{
		if (time->minutes >= 59)
		{
			time->hours += 1;
			time->minutes = 0;
			if (time->hours > TIME_FORMAT - 1)
			{
				time->hours = 0;
			}
		}
		else
		{
			time->minutes += 1;
		}
		time->secondes = 0;
	}
	time->time = time->hours + ((float)time->minutes / 60) + ((float)time->secondes / 3600);
	if (time->time >= TIME_FORMAT)
		time->time = 0.0f;
}

void DrawTime(t_time time, Screen screen)
{
	const int font_size = 30;
	const char *time_text = TextFormat("%02d:%02d", time.hours, time.minutes);
	int text_width = MeasureText(time_text, font_size);
	int padding = 10;
	int box_width = text_width + 2 * padding;
	int box_height = font_size + 10;

	int pos_x = 10;
	int pos_y = screen.height - box_height - 10;

	DrawRectangleRec((Rectangle){pos_x, pos_y, box_width, box_height},
					 (Color){0, 0, 0, 150});
	DrawRectangleLinesEx((Rectangle){pos_x, pos_y, box_width, box_height},
						 2.0f, RAYWHITE);
	DrawText(time_text, pos_x + (box_width - text_width) / 2,
			 pos_y + 5, font_size, RAYWHITE);
}

void DrawSky(t_time time, Screen screen, t_sun sun)
{
    t_sky_keyframe sky = GetSkyAt(time.time);
    Color mid = ColorLerp(sky.top, sky.horizon, 0.5f);

    // --- Bande 1 : zénith -> milieu (60% haut) ---
    int h1 = (int)(screen.height * 0.60f);
    DrawRectangleGradientV(0, 0, screen.width, h1, sky.top, mid);

    // --- Bande 2 : milieu -> horizon (40% bas) ---
    DrawRectangleGradientV(0, h1, screen.width, screen.height - h1, mid, sky.horizon);

    // --- Halo solaire : teinte chaude localisée près de l'horizon ---
    // On calcule la position du soleil (réutilise ton UpdateSun/DrawSun plus tard)
    Vector2 sun_pos = {
        sun.center.x + sun.radius * cosf(sun.angle),
        sun.center.y - sun.radius * sinf(sun.angle)
    };

    // Halo additionnel uniquement si le soleil est proche de l'horizon
    float sun_y_norm = 1.0f - (sun_pos.y / screen.height); // 0 = sol, 1 = haut
    float horizon_proximity = 1.0f - fabsf(sun_y_norm - 0.0f); // 1 près sol
    if (horizon_proximity > 0.0f && sky.sun_intensity > 0.1f)
    {
        // Dégradé radial simulé par cercles concentriques
        // (pas de shader pour rester pur Raylib, mais ça marche bien)
        const int layers = 40;
        const float max_r = screen.height * 0.5f;
        for (int i = layers; i > 0; i--)
        {
            float t = (float)i / layers;
            float r = max_r * t;
            float a = 80.0f * horizon_proximity * sky.sun_intensity * (1.0f - t);
            Color glow = { sky.sun_tint.r, sky.sun_tint.g, sky.sun_tint.b, (unsigned char)a };
            DrawCircleV((Vector2){ sun_pos.x, screen.height }, r, glow);
        }
    }
	float night_factor = 1.0f - sky.ambient; // 1 la nuit, 0 le jour
	DrawStars(screen, night_factor);
}

void UpdateSun(t_sun *sun, t_time time, Screen screen)
{
	float a = atanf((screen.height / 2) / (screen.width / 2));
	float angle_start = -PI + a;
	float angle_end = -(2 * PI) - a;

	float t = time.time / 24.0f;
	sun->angle = angle_start + t * (angle_end - angle_start);
}

void DrawSun(t_sun sun)
{
	Vector2 sun_pos = {
		sun.center.x + sun.radius * cosf(sun.angle),
		sun.center.y - sun.radius * sinf(sun.angle)};

	const int glow_layers = 5;
	const float max_radius = 60.0f;
	const Color sun_color = (Color){255, 210, 50, 255};

	for (int i = glow_layers; i > 0; i--)
	{
		float layer_radius = max_radius * (i / (float)glow_layers);
		float alpha = 30 * (i / (float)glow_layers);
		Color glow_color = (Color){sun_color.r, sun_color.g, sun_color.b, (unsigned char)alpha};
		DrawCircleV(sun_pos, layer_radius, glow_color);
	}

	DrawCircleV(sun_pos, 30, sun_color);
	DrawCircleV(sun_pos, 30, (Color){255, 255, 255, 150});
}

// float GetAmbientLight(t_time time)
// {
//     return GetSkyAt(time.time).ambient;
// }

// À ajouter dans Gameplay pour adapter les sprites
// float amb = GetAmbientLight(time);
// Color tint = (Color){ 255*amb, 255*amb, 255*amb, 255 }; // pour les sprites de jour/nuit
// DrawTexture(sprite, x, y, tint);

