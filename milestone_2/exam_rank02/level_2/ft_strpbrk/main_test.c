// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <string.h>

char	*ft_strpbrk(const char *s1, const char *s2);

int	main(void)
{
	printf("=== ft_strpbrk vs strpbrk ===\n");
	printf("\"hello\"/\"l\"  : ft=\"%s\" libc=\"%s\"\n",
		ft_strpbrk("hello", "l"), strpbrk("hello", "l"));
	printf("\"hello\"/\"xyz\": ft=%p libc=%p\n",
		(void *)ft_strpbrk("hello", "xyz"), (void *)strpbrk("hello", "xyz"));
	printf("\"\"/\"abc\"      : ft=%p libc=%p\n",
		(void *)ft_strpbrk("", "abc"), (void *)strpbrk("", "abc"));
	printf("\"hello\"/\"\"   : ft=%p libc=%p\n",
		(void *)ft_strpbrk("hello", ""), (void *)strpbrk("hello", ""));
	printf("\"abc\"/\"cba\"   : ft=\"%s\" libc=\"%s\"\n",
		ft_strpbrk("abc", "cba"), strpbrk("abc", "cba"));
	return (0);
}
