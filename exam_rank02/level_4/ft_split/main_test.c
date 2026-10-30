// NE PAS RENDRE — fichier de test
// Tests de ft_split : chaîne vide, que des séparateurs, un mot, plusieurs
// séparateurs (espace/tab/'\n'), tableau terminé par NULL. Tout est free.
#include <stdio.h>
#include <stdlib.h>

char	**ft_split(char *str);

static void	test(char *str)
{
	char	**tab;
	int		i;

	printf("ft_split(\"%s\") :\n", str);
	tab = ft_split(str);
	if (!tab)
	{
		printf("  NULL (malloc échoué)\n\n");
		return ;
	}
	i = 0;
	while (tab[i])
	{
		printf("  tab[%d] = \"%s\"\n", i, tab[i]);
		i++;
	}
	printf("  tab[%d] = %s (doit être NULL)\n", i, tab[i] ? "PAS NULL!" : "NULL");
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
	printf("\n");
}

int	main(void)
{
	test("");
	test("   \t \n  ");
	test("mot");
	test("  un deux\t trois\nquatre  ");
	test("a\tb c\nd");
	return (0);
}
