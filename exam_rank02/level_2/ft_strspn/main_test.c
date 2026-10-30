// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <string.h>

size_t	ft_strspn(const char *s, const char *accept);

int	main(void)
{
	printf("=== ft_strspn vs strspn ===\n");
	printf("\"hello\"/\"hel\"   : ft=%zu libc=%zu\n",
		ft_strspn("hello", "hel"), strspn("hello", "hel"));
	printf("\"hello\"/\"xyz\"   : ft=%zu libc=%zu\n",
		ft_strspn("hello", "xyz"), strspn("hello", "xyz"));
	printf("\"\"/\"abc\"         : ft=%zu libc=%zu\n",
		ft_strspn("", "abc"), strspn("", "abc"));
	printf("\"hello\"/\"\"      : ft=%zu libc=%zu\n",
		ft_strspn("hello", ""), strspn("hello", ""));
	printf("\"aabbcc\"/\"ab\"   : ft=%zu libc=%zu\n",
		ft_strspn("aabbcc", "ab"), strspn("aabbcc", "ab"));
	printf("\"hello\"/\"helo\"  : ft=%zu libc=%zu\n",
		ft_strspn("hello", "helo"), strspn("hello", "helo"));
	return (0);
}
