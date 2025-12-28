#include "raylib.h"
#include "inventaire.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void	ft_putendl_fd(char *s, int fd)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		write(fd, &s[i], 1);
		i++;
	}
	write(fd, "\n", 1);
}

void	draw_inventory(Objet *objet, Objet *fond)
{
	int	x;
	int	y;
	int	object_x;
	int	object_y;
	int	i;

	x = 0;
	y = 0;
	i = 0;
	while (fond != NULL)
	{
		if (i > 4)
		{
			y += fond->image.height + 5;
			i = 0;
			x = 0;
		}
		DrawTexture(fond->image, x, y, RAYWHITE);
		if (objet)
		{
			object_x = x + ((fond->image.width - objet->image.width) / 2);
			object_y = y + ((fond->image.height - objet->image.height) / 2);
			DrawTexture(objet->image, object_x, object_y, RAYWHITE);
			objet = objet->next;
		}
		x += fond->image.width + 5;
		i++;
		fond = fond->next;
	}
}

void	fill_element(Objet *objet, char *path, int number, char *nom)
{
	objet->image = LoadTexture(path);
	strcpy(objet->nom, nom);
	objet->quantite = number;
}

int	main(void)
{
	Objet	*fond;
	Objet	*objet;
	Objet	*tmp;
	int		i;

	objet = NULL;
	fond = NULL;
	i = 0;
	InitWindow(800, 400, "Inventaire");
	SetTargetFPS(60);
	while (i < 10)
	{
		add_objet(&fond);
		tmp = last_objet(fond);
		fill_element(tmp, "inventory.png", 1, "inventory");
		i++;
	}
	add_objet(&objet);
	fill_element(last_objet(objet), "image/Icon_01.png", 1, "icone_1");
	add_objet(&objet);
	fill_element(last_objet(objet), "image/Icon_02.png", 1, "icone_2");
	add_objet(&objet);
	fill_element(last_objet(objet), "image/Icon_03.png", 1, "icone_3");
	add_objet(&objet);
	fill_element(last_objet(objet), "image/Icon_04.png", 1, "icone_3");
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);
			draw_inventory(objet, fond);
		EndDrawing();
	}
	CloseWindow();
}
