// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char	*ft_strdup(char *src);

int	main(void)
{
	char	*d1;
	char	*d2;

	printf("=== ft_strdup ===\n");
	d1 = ft_strdup("Hello, 42!");
	printf("dup(\"Hello, 42!\") = \"%s\" (%s)\n", d1,
		strcmp(d1, "Hello, 42!") == 0 ? "OK" : "KO");
	d2 = ft_strdup("");
	printf("dup(\"\") = \"%s\" (%s)\n", d2, strcmp(d2, "") == 0 ? "OK" : "KO");
	printf("pointeurs différents : %s\n", d1 != (char *)"Hello, 42!"
		? "OK" : "KO");
	free(d1);
	free(d2);
	return (0);
}
