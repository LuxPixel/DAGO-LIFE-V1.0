#include "../../includes/dlf.h"

void	InitInventory(t_inventory *inv, int capacity)
{
	inv->items = NULL;
	inv->nb_items = 0;
	inv->capacity = capacity;
	inv->ui_open = false;
}

t_inv_item	*NewInvItem(int id, const char *nom, int prix, int qty)
{
	t_inv_item	*item;

	item = malloc(sizeof(t_inv_item));
	if (!item)
		return (NULL);
	item->id = id;
	strncpy(item->nom, nom, 49);
	item->nom[49] = '\0';
	item->prix = prix;
	item->quantite = qty;
	item->image = (Texture2D){0};
	item->next = NULL;
	return (item);
}

void	AddInvItem(t_inventory *inv, t_inv_item *item)
{
	t_inv_item	*curr;

	if (!item)
		return ;
	if (inv->items == NULL)
	{
		inv->items = item;
		inv->nb_items++;
		return ;
	}
	curr = inv->items;
	while (curr)
	{
		if (curr->id == item->id)
		{
			curr->quantite += item->quantite;
			free(item);
			return ;
		}
		if (curr->next == NULL)
			break ;
		curr = curr->next;
	}
	if (inv->nb_items < inv->capacity)
	{
		curr->next = item;
		inv->nb_items++;
	}
	else
		free(item);
}

bool	BuyItem(t_inventory *inv, int *money, int id,
		const char *nom, int prix, int qty)
{
	t_inv_item	*item;

	if (*money < prix)
		return (false);
	item = NewInvItem(id, nom, prix, qty);
	if (!item)
		return (false);
	AddInvItem(inv, item);
	*money -= prix;
	return (true);
}

bool	SellItem(t_inventory *inv, int *money, int id, int qty)
{
	t_inv_item	*curr;
	t_inv_item	*prev;
	int			prix_vente;

	prev = NULL;
	curr = inv->items;
	while (curr)
	{
		if (curr->id == id)
		{
			if (curr->quantite < qty)
				return (false);
			prix_vente = (curr->prix * qty) / 2;
			*money += prix_vente;
			curr->quantite -= qty;
			if (curr->quantite == 0)
			{
				if (prev)
					prev->next = curr->next;
				else
					inv->items = curr->next;
				free(curr);
				inv->nb_items--;
			}
			return (true);
		}
		prev = curr;
		curr = curr->next;
	}
	return (false);
}

void	FreeInventory(t_inventory *inv)
{
	t_inv_item	*curr;
	t_inv_item	*tmp;

	curr = inv->items;
	while (curr)
	{
		tmp = curr;
		curr = curr->next;
		if (tmp->image.id > 0)
			UnloadTexture(tmp->image);
		free(tmp);
	}
	inv->items = NULL;
	inv->nb_items = 0;
}
