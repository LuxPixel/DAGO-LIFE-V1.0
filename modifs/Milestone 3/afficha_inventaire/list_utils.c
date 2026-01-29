#include "raylib.h"
#include "inventaire.h"

Objet	*newItem(void)
{
	Objet	*new;

	new = malloc(sizeof(Objet));
	if (new == NULL)
		return (NULL);
	new->next = NULL;
	return (new);
}

void	addItem(Objet **objet)
{
	Objet	*tmp;

	tmp = *objet;
	if (tmp == NULL)
	{
		*objet = newItem();
		return ;
	}
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = newItem();
}

void	freeItem(Objet **objet)
{
	Objet	*tmp;

	while ((*objet) != NULL)
	{
		tmp = *objet;
		UnloadTexture(tmp->image);
		*objet = (*objet)->next;
	}
}

Objet	*lastItem(Objet *objet)
{
	while (objet->next != NULL)
		objet = objet->next;
	return (objet);
}
