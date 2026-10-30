// NE PAS RENDRE — fichier de test
// Tests de sort_list : vide, 1 élément, déjà trié, inversé, doublons,
// ordre croissant puis décroissant. Toute la liste est free à la fin.
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

int	ascending(int a, int b)
{
	return (a <= b);
}

int	descending(int a, int b)
{
	return (a >= b);
}

static t_list	*new_node(int data)
{
	t_list	*node;

	node = malloc(sizeof(t_list));
	node->data = data;
	node->next = NULL;
	return (node);
}

static t_list	*build(int *vals, int n)
{
	t_list	*head;

	head = NULL;
	while (--n >= 0)
	{
		t_list	*node = new_node(vals[n]);
		node->next = head;
		head = node;
	}
	return (head);
}

static void	print_list(t_list *list)
{
	while (list)
	{
		printf("%d%s", list->data, list->next ? " -> " : "");
		list = list->next;
	}
	printf("\n");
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

static void	test(int *vals, int n, char *label, int (*cmp)(int, int))
{
	t_list	*list;

	list = build(vals, n);
	printf("%s\nAvant  : ", label);
	print_list(list);
	list = sort_list(list, cmp);
	printf("Après : ");
	print_list(list);
	free_list(list);
	printf("\n");
}

int	main(void)
{
	int	un[] = {42};
	int	trie[] = {1, 2, 3, 4};
	int	inverse[] = {5, 4, 3, 2, 1};
	int	doublons[] = {3, 1, 2, 1, 3};

	printf("--- Liste vide ---\n");
	t_list *vide = sort_list(NULL, ascending);
	printf("Après : ");
	print_list(vide);
	printf("\n");

	test(un, 1, "--- Un seul élément ---", ascending);
	test(trie, 4, "--- Déjà trié ---", ascending);
	test(inverse, 5, "--- Ordre inversé ---", ascending);
	test(doublons, 5, "--- Avec doublons ---", ascending);
	test(trie, 4, "--- Tri décroissant (cmp inversé) ---", descending);
	return (0);
}
