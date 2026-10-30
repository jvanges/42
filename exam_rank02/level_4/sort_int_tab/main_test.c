// NE PAS RENDRE — fichier de test
// Tests de sort_int_tab : taille 0/1, déjà trié, inversé, doublons, négatifs.
#include <stdio.h>

void	sort_int_tab(int *tab, unsigned int size);

static void	print_tab(int *tab, unsigned int size)
{
	unsigned int	i;

	printf("[");
	i = 0;
	while (i < size)
	{
		printf("%d", tab[i]);
		if (i + 1 < size)
			printf(", ");
		i++;
	}
	printf("]\n");
}

static void	test(int *tab, unsigned int size)
{
	printf("Avant : ");
	print_tab(tab, size);
	sort_int_tab(tab, size);
	printf("Après : ");
	print_tab(tab, size);
	printf("\n");
}

int	main(void)
{
	int	vide[] = {0};
	int	un[] = {42};
	int	trie[] = {1, 2, 3, 4};
	int	inverse[] = {5, 4, 3, 2, 1};
	int	doublons[] = {3, 1, 2, 1, 3, 1};
	int	negatifs[] = {-5, 10, -2147483648, 0, 2147483647, -1};

	test(vide, 0);
	test(un, 1);
	test(trie, 4);
	test(inverse, 5);
	test(doublons, 6);
	test(negatifs, 6);
	return (0);
}
