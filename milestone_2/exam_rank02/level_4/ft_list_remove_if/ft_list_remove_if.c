/*
** ft_list_remove_if.c
** Auteur : jvan-ges
** Supprime (et free) les maillons dont data est "égale" à data_ref selon cmp.
*/

#include <stdlib.h>
#include "ft_list.h"

/*
** Parcourt avec un pointeur sur pointeur : begin_list pointe toujours sur
** le "next" qui désigne le maillon courant (la tête pour le premier).
** - si cmp(data, data_ref) == 0 : on détache le maillon en recopiant son
**   next dans le pointeur, puis on free le maillon, SANS avancer (le
**   nouveau maillon courant doit être testé à son tour).
** - sinon : on avance en pointant sur le next du maillon courant.
** Cette technique gère proprement la suppression en tête de liste.
*/
void	ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)())
{
	t_list	*tmp;

	while (*begin_list)
	{
		if (cmp((*begin_list)->data, data_ref) == 0)
		{
			tmp = *begin_list;
			*begin_list = tmp->next;
			free(tmp);
		}
		else
			begin_list = &(*begin_list)->next;
	}
}
