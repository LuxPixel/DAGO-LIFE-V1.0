#include "raylib.h"
#include "inventaire.h"

Objet	*new_objet(void)
{
	Objet	*new;

	new = malloc(sizeof(Objet));
	if (new == NULL)
		return (NULL);
	new->next = NULL;
	return (new);
}

void	add_objet(Objet **objet)
{
	Objet	*tmp;

	tmp = *objet;
	if (tmp == NULL)
	{
		*objet = new_objet();
		return ;
	}
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = new_objet();
}

void	free_objet(Objet **objet)
{
	Objet	*tmp;

	while ((*objet) != NULL)
	{
		tmp = *objet;
		UnloadTexture(tmp->image);
		*objet = (*objet)->next;
	}
}

Objet	*last_objet(Objet *objet)
{
	while (objet->next != NULL)
		objet = objet->next;
	return (objet);
}
