// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <stdlib.h>

int	*ft_rrange(int start, int end);

static void	print_rrange(int start, int end)
{
	int	*tab = ft_rrange(start, end);
	int	size = (end >= start) ? end - start + 1 : start - end + 1;
	int	i = 0;

	if (!tab)
	{
		printf("NULL\n");
		return ;
	}
	while (i < size)
		printf("%d ", tab[i++]);
	printf("\n");
	free(tab);
}

int	main(void)
{
	print_rrange(1, 3);   // 3 2 1
	print_rrange(-1, 2);  // 2 1 0 -1
	print_rrange(0, 0);   // 0
	print_rrange(0, -3);  // -3 -2 -1 0
	print_rrange(5, 4);   // 4 5
	return (0);
}
