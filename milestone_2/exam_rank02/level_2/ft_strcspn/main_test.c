// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <string.h>

size_t	ft_strcspn(const char *s, const char *reject);

int	main(void)
{
	printf("=== ft_strcspn vs strcspn ===\n");
	printf("\"hello\" / \"l\"     : ft=%zu libc=%zu\n",
		ft_strcspn("hello", "l"), strcspn("hello", "l"));
	printf("\"hello\" / \"xyz\"   : ft=%zu libc=%zu\n",
		ft_strcspn("hello", "xyz"), strcspn("hello", "xyz"));
	printf("\"\" / \"abc\"         : ft=%zu libc=%zu\n",
		ft_strcspn("", "abc"), strcspn("", "abc"));
	printf("\"hello\" / \"\"      : ft=%zu libc=%zu\n",
		ft_strcspn("hello", ""), strcspn("hello", ""));
	printf("\"123a45\" / \"abc\"  : ft=%zu libc=%zu\n",
		ft_strcspn("123a45", "abc"), strcspn("123a45", "abc"));
	printf("\"hello\" / \"h\"     : ft=%zu libc=%zu\n",
		ft_strcspn("hello", "h"), strcspn("hello", "h"));
	return (0);
}
