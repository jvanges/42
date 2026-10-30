// NE PAS RENDRE — fichier de test
// Tests de ft_list_remove_if : suppression en tête/milieu/fin, tout, rien, vide.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

void	ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)());

static int	cmp_str(void *a, void *b)
{
	return (strcmp((char *)a, (char *)b));
}

/*
** data pointe sur un littéral de chaîne : le sujet ne free que les maillons,
** pas les données, donc les data ne doivent pas être allouées ici.
*/
static t_list	*new_node(char *str)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	node->data = str;
	node->next = NULL;
	return (node);
}

static t_list	*build(char **vals, int n)
{
	t_list	*head;
	int		i;

	head = NULL;
	i = n - 1;
	while (i >= 0)
	{
		t_list	*node = new_node(vals[i]);
		node->next = head;
		head = node;
		i--;
	}
	return (head);
}

static void	print_list(t_list *list)
{
	if (!list)
		printf("(liste vide)\n");
	while (list)
	{
		printf("[%s] -> ", (char *)list->data);
		list = list->next;
	}
	printf("NULL\n");
}

static void	free_list(t_list *list)
{
	t_list	*tmp;

	while (list)
	{
		tmp = list->next;
		free(list);
		list = tmp;
	}
}

static void	run(char **vals, int n, char *ref)
{
	t_list	*list;

	printf("Avant  : ");
	list = build(vals, n);
	print_list(list);
	ft_list_remove_if(&list, ref, cmp_str);
	printf("Après suppression de \"%s\" : ", ref);
	print_list(list);
	free_list(list);
	printf("\n");
}

int	main(void)
{
	char	*aucun[] = {"abc"};
	char	*un[] = {"abc"};
	char	*tete[] = {"x", "y", "z"};
	char	*milieu[] = {"a", "b", "a", "c"};
	char	*tous[] = {"k", "k", "k"};

	printf("--- Liste vide ---\n");
	t_list *vide = NULL;
	ft_list_remove_if(&vide, "abc", cmp_str);
	print_list(vide);
	printf("\n");

	printf("--- Aucun élément à supprimer ---\n");
	run(aucun, 1, "zzz");
	printf("--- Un seul élément, supprimé ---\n");
	run(un, 1, "abc");
	printf("--- Suppression en tête ---\n");
	run(tete, 3, "x");
	printf("--- Suppressions multiples (dont tête) ---\n");
	run(milieu, 4, "a");
	printf("--- Tous les éléments supprimés ---\n");
	run(tous, 3, "k");
	return (0);
}
