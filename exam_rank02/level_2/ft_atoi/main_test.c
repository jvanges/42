// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <stdlib.h>

int	ft_atoi(const char *str);

int	main(void)
{
	const char	*tests[] = {
		"42", "-42", "   123", "\t\n\v\f\r 456", "+789", "  -0036",
		"12abc", "abc", "0", "2147483647", "-2147483648", "  +  5", "-"
	};
	size_t		i;

	printf("=== ft_atoi vs atoi ===\n");
	i = 0;
	while (i < sizeof(tests) / sizeof(*tests))
	{
		printf("[%-14s] ft=%d atoi=%d %s\n", tests[i], ft_atoi(tests[i]),
			atoi(tests[i]),
			ft_atoi(tests[i]) == atoi(tests[i]) ? "OK" : "KO");
		i++;
	}
	return (0);
}
