#include "../../includes/dlf.h"

void InitInventory(Inventory *inv, int capacity)
{
	inv->items = NULL;
	inv->nb_items = 0;
	inv->capacity = capacity;
	inv->ui_open = false;
}

Item *NewInvItem(int id, const char *name, int price, int qty)
{
	Item *item;

	item = malloc(sizeof(Item));
	if (!item)
		return (NULL);
	item->id = id;
	strncpy(item->name, name, 49);
	item->name[49] = '\0';
	item->price = price;
	item->quantity = qty;
	item->image = (Texture2D){0};
	item->next = NULL;
	return (item);
}

void AddInvItem(Inventory *inv, Item *item)
{
	Item *curr;

	if (!item)
		return;
	if (inv->items == NULL)
	{
		inv->items = item;
		inv->nb_items++;
		return;
	}
	curr = inv->items;
	while (curr)
	{
		if (curr->id == item->id)
		{
			curr->quantity += item->quantity;
			free(item);
			return;
		}
		if (curr->next == NULL)
			break;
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

bool BuyItem(Inventory *inv, int *money, int id,
			 const char *name, int price, int qty)
{
	Item *item;

	if (*money < price)
		return (false);
	item = NewInvItem(id, name, price, qty);
	if (!item)
		return (false);
	AddInvItem(inv, item);
	*money -= price;
	return (true);
}

bool SellItem(Inventory *inv, int *money, int id, int qty)
{
	Item *curr;
	Item *prev;
	int sell_price;

	prev = NULL;
	curr = inv->items;
	while (curr)
	{
		if (curr->id == id)
		{
			if (curr->quantity < qty)
				return (false);
			sell_price = (curr->price * qty) / 2;
			*money += sell_price;
			curr->quantity -= qty;
			if (curr->quantity == 0)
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

void FreeInventory(Inventory *inv)
{
	Item *curr;
	Item *tmp;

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
