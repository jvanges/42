// NE PAS RENDRE — fichier de test
#include <stdio.h>

int	ft_atoi_base(const char *str, int str_base);

int	main(void)
{
	printf("%d\n", ft_atoi_base("12fdb3", 16));       /* 1244595 */
	printf("%d\n", ft_atoi_base("12FDB3", 16));       /* 1244595 */
	printf("%d\n", ft_atoi_base("-aa", 16));          /* -170 */
	printf("%d\n", ft_atoi_base("101", 2));           /* 5 */
	printf("%d\n", ft_atoi_base("102", 2));           /* 5 puis arrêt sur '2' -> 5 */
	printf("%d\n", ft_atoi_base("123", 4));           /* 27 */
	printf("%d\n", ft_atoi_base("", 10));             /* 0 */
	printf("%d\n", ft_atoi_base("7fffffff", 16));     /* 2147483647 */
	printf("%d\n", ft_atoi_base("-80000000", 16));    /* -2147483648 */
	printf("%d\n", ft_atoi_base("42", 10));           /* 42 */
	printf("%d\n", ft_atoi_base("-42", 10));          /* -42 */
	printf("%d\n", ft_atoi_base("42", 1));            /* base invalide -> 0 */
	printf("%d\n", ft_atoi_base("42", 17));           /* base invalide -> 0 */
	return (0);
}
