// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <stdlib.h>

int	*ft_range(int start, int end);

static void	print_range(int start, int end)
{
	int	*tab;
	int	size;
	int	i;

	tab = ft_range(start, end);
	size = (end >= start) ? end - start + 1 : start - end + 1;
	if (!tab)
	{
		printf("NULL\n");
		return ;
	}
	i = 0;
	while (i < size)
		printf("%d ", tab[i++]);
	printf("\n");
	free(tab);
}

int	main(void)
{
	print_range(1, 3);   // 1 2 3
	print_range(-1, 2);  // -1 0 1 2
	print_range(0, 0);   // 0
	print_range(0, -3);  // 0 -1 -2 -3
	print_range(5, 4);   // 5 4
	return (0);
}
