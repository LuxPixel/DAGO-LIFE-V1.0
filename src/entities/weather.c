#include "../../includes/dlf.h"
#include <raylib.h>
#include <stdio.h>

// FOG 
static void	InitFogLayer(t_cloud *n, int nb, float v_min, float v_max)
{
	int	i;
	int	w;
	int	h;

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

static void	UpdateFogLayer(t_cloud *n, int nb)
{
	int	i;
	int	w;
	int	h;

	w = GetScreenWidth();
	h = GetScreenHeight();
	i = 0;
	while (i < nb)
	{
		n[i].pos.x += n[i].speed_x;
		n[i].pos.y += n[i].speed_y;
		
		if (n[i].pos.x > w + 60)
			n[i].pos.x = -60;
		if (n[i].pos.x < -60)
			n[i].pos.x = w + 60;
		
		if (n[i].pos.y > h / 2)
			n[i].pos.y = h / 2;
		if (n[i].pos.y < 50)
			n[i].pos.y = 50;
		i++;
	}
}

static void DrawCloud(Vector2 position, float size)
{
	Color lightGray = (Color){240, 240, 240, 255};
	Color white = WHITE;
	Color darkWhite = (Color){220, 220, 220, 255};

	// Base du nuage (parties plus sombres en bas)
	DrawCircleV((Vector2){position.x, position.y + size*0.1f}, size, darkWhite);
	DrawCircleV((Vector2){position.x + size*0.8f, position.y - size*0.1f}, size*0.8f, darkWhite);
	DrawCircleV((Vector2){position.x + size*1.5f, position.y + size*0.1f}, size*0.9f, darkWhite);
	
	// Parties supérieurs (plus claires)
	DrawCircleV((Vector2){position.x - size*0.3f, position.y - size*0.2f}, size*0.7f, lightGray);
	DrawCircleV((Vector2){position.x + size*0.5f, position.y - size*0.3f}, size*0.8f, white);
	DrawCircleV((Vector2){position.x + size*1.3f, position.y - size*0.2f}, size*0.7f, lightGray);
	DrawCircleV((Vector2){position.x + size*1.8f, position.y}, size*0.6f, lightGray);
}

static void	DrawFogLayer(t_cloud *n, int nb)
{
	int		i;

	i = 0;
	while (i < nb)
	{
		DrawCloud(n[i].pos, n[i].size);
		i++;
	}
}

// SMOKE 

static void	DrawSmokeParticle(Vector2 pos, float size, float alpha)
{
	DrawCircleV(pos, size, Fade(WHITE, alpha * 0.4f));
	DrawCircleV(pos, size * 0.85f, Fade(WHITE, alpha * 0.3f));
	DrawCircleV(pos, size * 0.66f, Fade(WHITE, alpha * 0.2f));
	DrawCircleV(pos, size * 0.40f, Fade(WHITE, alpha * 0.1f));
}

static void	UpdateSmoke(t_weather *w, float dt)
{
	int	i;

	(void)dt;
	i = 0;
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
			break ;
		}
		i++;
	}
	i = 0;
	while (i < MAX_SMOKE_PARTICLES)
	{
		if (w->smoke[i].active)
		{
			w->smoke[i].wobble += 0.05f;
			w->smoke[i].position.x += sinf(w->smoke[i].wobble) * 0.3f;
			w->smoke[i].position.x += w->smoke[i].velocity.x;
			w->smoke[i].position.y += w->smoke[i].velocity.y;
			w->smoke[i].size += 0.015f;
			w->smoke[i].alpha *= 0.992f;
			if (w->smoke[i].alpha <= 0.005f)
				w->smoke[i].active = false;
		}
		i++;
	}
}

static void	DrawSmoke(t_weather *w)
{
	int	i;

	BeginBlendMode(BLEND_ADDITIVE);
	i = 0;
	while (i < MAX_SMOKE_PARTICLES)
	{
		if (w->smoke[i].active)
			DrawSmokeParticle(w->smoke[i].position,
				w->smoke[i].size, w->smoke[i].alpha);
		i++;
	}
	EndBlendMode();
}

// RAIN 

static void	InitRain(t_weather *w)
{
	int	i;
	int	sw;
	int	sh;

	sw = GetScreenWidth();
	sh = GetScreenHeight();
	i = 0;
	w->rain_sound = LoadSound("assets/sounds/rain.mp3");
	while (i < MAX_RAIN_DROPS)
	{
		w->rain[i].pos.x = GetRandomValue(0, sw);
		w->rain[i].pos.y = GetRandomValue(0, sh);
		w->rain[i].speed = 250 + GetRandomValue(0, 300);
		w->rain[i].length = 10 + GetRandomValue(0, 15);
		i++;
	}
}

static void	UpdateRain(t_weather *w, float dt)
{
	int				i;
	int				sw;
	int				sh;
	static int		frame = -1;
	//double	time_since_begin;

	i = 0;
	sw = GetScreenWidth();
	sh = GetScreenHeight();
	if (frame == -1)
		frame = w->rain_sound.frameCount;
	//time_since_begin = GetTime();
	printf("%d\n", w->rain_sound.frameCount);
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
	if (FileExists("assets/sounds/rain.mp3") && frame >= (int)w->rain_sound.frameCount)
	{
		PlaySound(w->rain_sound);
		frame = 0;
	}
	else
		frame++;
}

static void	DrawRain(t_weather *w)
{
	int	i;

	i = 0;
	while (i < MAX_RAIN_DROPS)
	{
		DrawLine(w->rain[i].pos.x, w->rain[i].pos.y,
			w->rain[i].pos.x,
			w->rain[i].pos.y + w->rain[i].length,
			Fade(BLUE, 0.6f));
		i++;
	}
}

//THUNDER 

static void	DrawLightning(int posi, int posj, int k)
{
	int	i;
	int	j;
	int	af_i;
	int	af_j;
	int	x;

	i = posi;
	j = posj;
	x = 0;
	while (x < k)
	{
		af_i = i + GetRandomValue(-20, 20);
		af_j = j + 20;
		DrawLineEx((Vector2){i, j}, (Vector2) {af_i, af_j}, 3, WHITE);
		i = af_i;
		j = af_j;
		x += 20;
	}
}

static void	UpdateThunder(t_weather *w, float dt)
{
	w->thunder_timer += dt;
	if (w->thunder_timer > GetRandomValue(3, 6))
	{
		w->thunder_timer = 0;
		w->lightning_flash = true;
		w->lightning_draw = true;
		if (w->thunder_sound_loaded)
			PlaySound(w->thunder_sound);
	}
}

static void	DrawThunder(t_weather *w)
{
	int	sw;

	sw = GetScreenWidth();
	if (w->lightning_flash)
		w->lightning_flash = false;
	if (w->lightning_draw)
	{
		DrawLightning(GetRandomValue(100, sw - 100), 0,
			GetScreenHeight());
		w->lightning_draw = false;
	}
}

// PUBLIC API 

void	InitWeather(t_weather *w)
{
	memset(w, 0, sizeof(t_weather));
	w->fog_active = false;
	w->smoke_active = false;
	w->rain_active = true;
	w->thunder_active = true;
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
}

void	UpdateWeather(t_weather *w, float dt)
{
	if (w->fog_active)
	{
		UpdateFogLayer(w->fog, FOG_CLOUDS_COUNT);
	}
	if (w->smoke_active)
		UpdateSmoke(w, dt);
	if (w->rain_active)
		UpdateRain(w, dt);
	if (w->thunder_active)
		UpdateThunder(w, dt);
}

void	DrawWeather(t_weather *w)
{
	if (w->rain_active)
		DrawRain(w);
	if (w->fog_active)
	{
		DrawFogLayer(w->fog, FOG_CLOUDS_COUNT);
	}
	if (w->smoke_active)
		DrawSmoke(w);
	if (w->thunder_active)
		DrawThunder(w);
}

void	UnloadWeather(t_weather *w)
{
	if (w->thunder_sound_loaded)
		UnloadSound(w->thunder_sound);
}
