/*
** ft_list_foreach.c
** Auteur : jvan-ges
** Applique la fonction f à la donnée de chaque maillon de la liste.
*/

#include "ft_list.h"

/*
** Parcourt itératif : pour chaque maillon, on applique (*f) à son champ
** data, puis on avance au maillon suivant. Une liste NULL ne fait rien.
*/
void	ft_list_foreach(t_list *begin_list, void (*f)(void *))
{
	while (begin_list)
	{
		(*f)(begin_list->data);
		begin_list = begin_list->next;
	}
}
