// NE PAS RENDRE — fichier de test

#include <stdio.h>
#include <limits.h>

void	ft_swap(int *a, int *b);

/*
** Cas normaux, valeurs identiques et valeurs extrêmes (INT_MIN/INT_MAX).
*/
int	main(void)
{
	int		a;
	int		b;
	int		errors;

	errors = 0;
	a = 42;
	b = -7;
	ft_swap(&a, &b);
	printf("swap 42 / -7     : a=%d b=%d (attendu a=-7 b=42) %s\n", a, b,
		(a == -7 && b == 42) ? "OK" : "KO");
	errors += !(a == -7 && b == 42);
	a = 5;
	b = 5;
	ft_swap(&a, &b);
	printf("swap valeurs égales : a=%d b=%d (attendu 5 et 5) %s\n", a, b,
		(a == 5 && b == 5) ? "OK" : "KO");
	errors += !(a == 5 && b == 5);
	a = INT_MIN;
	b = INT_MAX;
	ft_swap(&a, &b);
	printf("swap INT_MIN/MAX : a=%d b=%d (attendu a=%d b=%d) %s\n", a, b,
		INT_MAX, INT_MIN, (a == INT_MAX && b == INT_MIN) ? "OK" : "KO");
	errors += !(a == INT_MAX && b == INT_MIN);
	return (errors != 0);
}
