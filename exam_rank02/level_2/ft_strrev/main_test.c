// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <string.h>

char	*ft_strrev(char *str);

static void	test(char *src, const char *attendu)
{
	char	buf[64];
	char	*ret;

	strcpy(buf, src);
	ret = ft_strrev(buf);
	printf("ft_strrev(\"%s\") = \"%s\" %s (retour == str : %s)\n",
		src, buf, strcmp(buf, attendu) == 0 ? "OK" : "KO",
		ret == buf ? "OK" : "KO");
}

int	main(void)
{
	printf("=== ft_strrev ===\n");
	test("hello", "olleh");
	test("", "");
	test("a", "a");
	test("ab", "ba");
	test("abc", "cba");
	test("42 exam", "maxe 24");
	return (0);
}
