/*
** sort_list.c
** Auteur : jvan-ges
** Trie une liste d'int selon la fonction de comparaison cmp, renvoie la tête.
*/

#include "list.h"

/*
** Tri à bulles sur le contenu des maillons (on échange les data, pas les
** maillons). cmp(a, b) renvoie non nul si a et b sont dans le bon ordre,
** 0 sinon : quand cmp renvoie 0 on échange swap. On recommence tant qu'un
** parcours a fait au moins un échange. La tête de liste ne change jamais
** puisque seuls les contenus bougent.
*/
t_list	*sort_list(t_list *lst, int (*cmp)(int, int))
{
	t_list	*node;
	int		tmp;
	int		swapped;

	swapped = 1;
	while (swapped)
	{
		swapped = 0;
		node = lst;
		while (node && node->next)
		{
			if (!cmp(node->data, node->next->data))
			{
				tmp = node->data;
				node->data = node->next->data;
				node->next->data = tmp;
				swapped = 1;
			}
			node = node->next;
		}
	}
	return (lst);
}
