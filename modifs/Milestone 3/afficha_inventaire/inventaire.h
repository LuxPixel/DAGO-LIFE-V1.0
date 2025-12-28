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

Objet	*new_objet(void);
void	add_objet(Objet **objet);
void	free_objet(Objet **objet);
Objet	*last_objet(Objet *objet);

#endif
