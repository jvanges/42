// NE PAS RENDRE — fichier de test
#include <stdio.h>

int	ft_strcmp(char *s1, char *s2);

int	main(void)
{
	printf("=== ft_strcmp (0 attendu : égal, sinon signe du premier écart) ===\n");
	printf("\"abc\" vs \"abc\"   -> %d\n", ft_strcmp("abc", "abc"));
	printf("\"\" vs \"\"         -> %d\n", ft_strcmp("", ""));
	printf("\"abc\" vs \"abd\"   -> %d\n", ft_strcmp("abc", "abd"));
	printf("\"abd\" vs \"abc\"   -> %d\n", ft_strcmp("abd", "abc"));
	printf("\"abc\" vs \"abcd\"  -> %d\n", ft_strcmp("abc", "abcd"));
	printf("\"abcd\" vs \"abc\"  -> %d\n", ft_strcmp("abcd", "abc"));
	printf("\"\\200\" vs \"a\"     -> %d\n", ft_strcmp("\200", "a"));
	return (0);
}
