// NE PAS RENDRE — fichier de test
#include <stdio.h>

int	is_power_of_2(unsigned int n);

int	main(void)
{
	unsigned int	tests[] = {0, 1, 2, 3, 4, 5, 8, 16, 1024, 1023,
		(unsigned int)-1, 2147483648U, 2147483647U, 6, 7};
	size_t			i;
	int				attendu[] = {0, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0, 1, 0, 0, 0};

	printf("=== is_power_of_2 ===\n");
	i = 0;
	while (i < sizeof(tests) / sizeof(*tests))
	{
		printf("is_power_of_2(%u) = %d %s\n", tests[i],
			is_power_of_2(tests[i]),
			is_power_of_2(tests[i]) == attendu[i] ? "OK" : "KO");
		i++;
	}
	return (0);
}
