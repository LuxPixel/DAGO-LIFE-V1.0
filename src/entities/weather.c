#include "../../includes/dlf.h"

// FOG
static void InitFogLayer(t_cloud *n, int nb, float v_min, float v_max)
{
	int i, w, h;
	w = GetScreenWidth();
	h = GetScreenHeight();
	i = 0;
	while (i < nb)
	{
		n[i].pos = (Vector2){GetRandomValue(0, w),
							 GetRandomValue(0, h * 0.4f)};
		n[i].size = (float)GetRandomValue(20, 70);
		n[i].speed_x = ((float)GetRandomValue((int)(v_min * 100),
											  (int)(v_max * 100))) / 100.0f;
		n[i].speed_y = ((float)GetRandomValue(-1, 1)) / 50.0f;
		i++;
	}
}

static void UpdateFogLayer(t_cloud *n, int nb)
{
	int i, w, h;
	w = GetScreenWidth();
	h = GetScreenHeight();
	i = 0;
	while (i < nb)
	{
		n[i].pos.x += n[i].speed_x;
		n[i].pos.y += n[i].speed_y;

		if (n[i].pos.x > w + 60) n[i].pos.x = -60;
		if (n[i].pos.x < -60)    n[i].pos.x = w + 60;
		if (n[i].pos.y > h / 2)  n[i].pos.y = h / 2;
		if (n[i].pos.y < 50)     n[i].pos.y = 50;
		i++;
	}
}

static void DrawCloud(Vector2 position, float size, float light_factor)
{
	Color white     = (Color){255 * light_factor, 255 * light_factor, 255 * light_factor, 255};
    Color lightGray = (Color){240 * light_factor, 240 * light_factor, 240 * light_factor, 255};
    Color darkWhite = (Color){220 * light_factor, 220 * light_factor, 220 * light_factor, 255};

	DrawCircleV((Vector2){position.x, position.y + size * 0.1f}, size, darkWhite);
	DrawCircleV((Vector2){position.x + size * 0.8f, position.y - size * 0.1f}, size * 0.8f, darkWhite);
	DrawCircleV((Vector2){position.x + size * 1.5f, position.y + size * 0.1f}, size * 0.9f, darkWhite);

	DrawCircleV((Vector2){position.x - size * 0.3f, position.y - size * 0.2f}, size * 0.7f, lightGray);
	DrawCircleV((Vector2){position.x + size * 0.5f, position.y - size * 0.3f}, size * 0.8f, white);
	DrawCircleV((Vector2){position.x + size * 1.3f, position.y - size * 0.2f}, size * 0.7f, lightGray);
	DrawCircleV((Vector2){position.x + size * 1.8f, position.y}, size * 0.6f, lightGray);
}

static void DrawFogLayer(t_cloud *n, int nb, float light_factor)
{
    int i = 0;
    while (i < nb) { 
        DrawCloud(n[i].pos, n[i].size, light_factor); 
        i++; 
    }
}

// SMOKE
static void DrawSmokeParticle(Vector2 pos, float size, float alpha)
{
	DrawCircleV(pos, size, Fade(WHITE, alpha * 0.4f));
	DrawCircleV(pos, size * 0.85f, Fade(WHITE, alpha * 0.3f));
	DrawCircleV(pos, size * 0.66f, Fade(WHITE, alpha * 0.2f));
	DrawCircleV(pos, size * 0.40f, Fade(WHITE, alpha * 0.1f));
}

static void UpdateSmoke(Weather *w, float dt)
{
	int i = 0;
	while (i < MAX_SMOKE_PARTICLES)
	{
		if (!w->smoke[i].active)
		{
			w->smoke[i].active = true;
			w->smoke[i].position = (Vector2){
				w->smoke_origin.x + GetRandomValue(-30, 30),
				w->smoke_origin.y + GetRandomValue(-5, 5)};
			w->smoke[i].velocity = (Vector2){
				GetRandomValue(-5, 5) / 15.0f,
				-GetRandomValue(5, 15) / 15.0f};
			w->smoke[i].size = GetRandomValue(6, 13);
			w->smoke[i].alpha = GetRandomValue(10, 25) / 100.0f;
			w->smoke[i].wobble = GetRandomValue(0, 260) * DEG2RAD;
			break;
		}
		i++;
	}
	i = 0;
	while (i < MAX_SMOKE_PARTICLES)
	{
		if (w->smoke[i].active)
		{
			w->smoke[i].wobble += 0.05f * dt;
			w->smoke[i].position.x += sinf(w->smoke[i].wobble) * 0.3f * dt;
			w->smoke[i].position.x += w->smoke[i].velocity.x * dt;
			w->smoke[i].position.y += w->smoke[i].velocity.y * dt;
			w->smoke[i].size  += 0.015f * dt;
			w->smoke[i].alpha -= 0.5f * dt;
			if (w->smoke[i].alpha <= 0.005f)
				w->smoke[i].active = false;
		}
		i++;
	}
}

static void DrawSmoke(Weather *w)
{
	int i = 0;
	BeginBlendMode(BLEND_ADDITIVE);
	while (i < MAX_SMOKE_PARTICLES)
	{
		if (w->smoke[i].active)
			DrawSmokeParticle(w->smoke[i].position, w->smoke[i].size, w->smoke[i].alpha);
		i++;
	}
	EndBlendMode();
}

// RAIN
static void InitRain(Weather *w)
{
	int i, sw, sh;
	sw = GetScreenWidth();
	sh = GetScreenHeight();
	i = 0;
	w->rain_sound = (Sound){0};
	if (FileExists("assets/sounds/rain.mp3"))
		w->rain_sound = LoadSound("assets/sounds/rain.mp3");
	while (i < MAX_RAIN_DROPS)
	{
		w->rain[i].pos.x  = GetRandomValue(0, sw);
		w->rain[i].pos.y  = GetRandomValue(0, sh);
		w->rain[i].speed  = 250 + GetRandomValue(0, 300);
		w->rain[i].length = 10 + GetRandomValue(0, 15);
		i++;
	}
}

static void UpdateRain(Weather *w, float dt)
{
	int i, sw, sh;
	static double time_since_begin;
	double actual;

	i = 0;
	sw = GetScreenWidth();
	sh = GetScreenHeight();
	while (i < MAX_RAIN_DROPS)
	{
		w->rain[i].pos.y += w->rain[i].speed * dt;
		if (w->rain[i].pos.y > sh)
		{
			w->rain[i].pos.y = -10;
			w->rain[i].pos.x = GetRandomValue(0, sw);
		}
		i++;
	}
	actual = GetTime();
	if (w->rain_active && (!IsSoundPlaying(w->rain_sound) || (actual - time_since_begin) > 13))
	{
		if (w->rain_sound.frameCount > 0)
			PlaySound(w->rain_sound);
		time_since_begin = actual;
	}
	if (!w->rain_active)
		StopSound(w->rain_sound);
}

static void DrawRain(Weather *w)
{
	int i = 0;
	while (i < MAX_RAIN_DROPS)
	{
		DrawLine(w->rain[i].pos.x, w->rain[i].pos.y,
				 w->rain[i].pos.x, w->rain[i].pos.y + w->rain[i].length,
				 Fade(BLUE, 0.6f));
		i++;
	}
}

// THUNDER
static void DrawLightning(int posi, int posj, int k)
{
	int i = posi, j = posj, x = 0;
	while (x < k)
	{
		int af_i = i + GetRandomValue(-20, 20);
		int af_j = j + 20;
		DrawLineEx((Vector2){i, j}, (Vector2){af_i, af_j}, 3, WHITE);
		i = af_i;
		j = af_j;
		x += 20;
	}
}

static void UpdateThunder(Weather *w, float dt)
{
	w->thunder_timer += dt;
	if (w->thunder_timer > GetRandomValue(3, 6))
	{
		w->thunder_timer  = 0;
		w->lightning_flash = true;
		w->lightning_draw  = true;
		if (w->thunder_sound_loaded)
			PlaySound(w->thunder_sound);
	}
}

static void DrawThunder(Weather *w)
{
	int sw = GetScreenWidth();
	if (w->lightning_flash) w->lightning_flash = false;
	if (w->lightning_draw)
	{
		DrawLightning(GetRandomValue(100, sw - 100), 0, GetScreenHeight());
		w->lightning_draw = false;
	}
}

// PUBLIC API
void InitWeather(Weather *w)
{
	memset(w, 0, sizeof(Weather));
	w->fog_active   = true;
	w->smoke_active = false;
	w->rain_active  = false;
	w->thunder_active = false;
	w->smoke_origin = (Vector2){GetScreenWidth() * 0.8f,
								GetScreenHeight() * 0.65f};
	InitFogLayer(w->fog, FOG_CLOUDS_COUNT, 0.1f, 0.3f);
	InitRain(w);
	w->thunder_timer = 0;
	w->thunder_sound_loaded = false;
	if (FileExists("assets/sounds/thunder.mp3"))
	{
		w->thunder_sound = LoadSound("assets/sounds/thunder.mp3");
		w->thunder_sound_loaded = true;
	}
	w->day_night_light = 0.5f;
}

void UpdateWeather(Weather *w, float dt)
{
	if (w->fog_active)     UpdateFogLayer(w->fog, FOG_CLOUDS_COUNT);
	if (w->smoke_active)   UpdateSmoke(w, dt);
	if (w->rain_active)    UpdateRain(w, dt);
	if (w->thunder_active) UpdateThunder(w, dt);
}

void DrawWeather(Weather *w)
{
	if (w->rain_active)    DrawRain(w);
	if (w->fog_active)     DrawFogLayer(w->fog, FOG_CLOUDS_COUNT, w->day_night_light);
	if (w->smoke_active)   DrawSmoke(w);
	if (w->thunder_active) DrawThunder(w);
}

void UnloadWeather(Weather *w)
{
    if (w->thunder_sound_loaded) UnloadSound(w->thunder_sound);
    if (w->rain_sound.frameCount > 0) UnloadSound(w->rain_sound);
}
