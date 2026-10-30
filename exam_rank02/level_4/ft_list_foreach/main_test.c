// NE PAS RENDRE — fichier de test
// Tests de ft_list_foreach : listes de 0, 1 et 3 éléments.
#include <stdio.h>
#include <stdlib.h>
#include "ft_list.h"

void	ft_list_foreach(t_list *begin_list, void (*f)(void *));

static void	print_data(void *data)
{
	printf("[%s]\n", (char *)data);
}

static void	upper_data(void *data)
{
	char	*s;

	s = (char *)data;
	while (*s)
	{
		if (*s >= 'a' && *s <= 'z')
			*s -= 32;
		s++;
	}
}

static t_list	*new_node(void *data)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	node->data = data;
	node->next = NULL;
	return (node);
}

int	main(void)
{
	char	s0[] = "début";
	char	s1[] = "hello";
	char	s2[] = "world";
	t_list	*list;
	t_list	*one;

	printf("--- Liste vide (aucun affichage attendu) ---\n");
	ft_list_foreach(NULL, print_data);

	printf("--- Liste d'un seul élément ---\n");
	one = new_node(s2);
	ft_list_foreach(one, print_data);
	free(one);

	printf("--- Liste de 3 éléments : affichage ---\n");
	list = new_node(s0);
	list->next = new_node(s1);
	list->next->next = new_node(s2);
	ft_list_foreach(list, print_data);

	printf("--- Même liste, passage en majuscules, puis re-affichage ---\n");
	ft_list_foreach(list, upper_data);
	ft_list_foreach(list, print_data);

	free(list->next->next);
	free(list->next);
	free(list);
	return (0);
}
