// NE PAS RENDRE — fichier de test
// Tests de ft_itoa : 0, positifs, négatifs, INT_MIN, INT_MAX (tout est free).
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

char	*ft_itoa(int nbr);

static void	test(int n)
{
	char	*str;

	str = ft_itoa(n);
	if (!str)
		printf("ft_itoa(%d) -> NULL (malloc échoué)\n", n);
	else
	{
		printf("ft_itoa(%d) -> \"%s\"\n", n, str);
		free(str);
	}
}

int	main(void)
{
	test(0);
	test(1);
	test(42);
	test(-42);
	test(1000);
	test(-1000);
	test(2147483647);
	test(-2147483648);
	printf("(attendu : 0, 1, 42, -42, 1000, -1000, 2147483647, -2147483648)\n");
	return (0);
}
