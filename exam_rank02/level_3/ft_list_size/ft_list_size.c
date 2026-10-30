/*
** ft_list_size.c
** Auteur : jvan-ges
** Retourne le nombre d'éléments d'une liste chaînée.
*/

#include "ft_list.h"

/* Simple parcours de la liste en comptant les maillons. */
int	ft_list_size(t_list *begin_list)
{
	int	count;

	count = 0;
	while (begin_list)
	{
		count++;
		begin_list = begin_list->next;
	}
	return (count);
}
