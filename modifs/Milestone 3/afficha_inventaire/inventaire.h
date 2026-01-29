#ifndef INVENTAIRE_H
# define INVENTAIRE_H

# include "raylib.h"
# include <stdlib.h>

typedef struct s_objet{
    char			nom[50];
    int				id;
    int				prix;
	Texture2D		image;
    int				quantite;
	struct s_objet	*next;
} Objet;

Objet	*newItem(void);
void	addItem(Objet **objet);
void	freeItem(Objet **objet);
Objet	*lastItem(Objet *objet);

#endif
