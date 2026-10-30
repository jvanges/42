/*
** fizzbuzz.c
** auteur : jvan-ges
** Programme qui affiche les nombres de 1 à 100, en remplaçant les
** multiples de 3 par "fizz", de 5 par "buzz", et des deux par "fizzbuzz".
*/

#include <unistd.h>

/*
** Affichage récursif d'un nombre (positif) chiffre par chiffre :
** on descend jusqu'au chiffre le plus à gauche puis on écrit en remontant.
*/
static void	put_nbr(int n)
{
	char	c;

	if (n > 9)
		put_nbr(n / 10);
	c = (n % 10) + '0';
	write(1, &c, 1);
}

/*
** Le test sur 15 (3 * 5) doit passer en premier, sinon les multiples
** de 15 seraient interceptés par le test sur 3.
*/
int	main(void)
{
	int	i;

	i = 1;
	while (i <= 100)
	{
		if (i % 15 == 0)
			write(1, "fizzbuzz", 8);
		else if (i % 3 == 0)
			write(1, "fizz", 4);
		else if (i % 5 == 0)
			write(1, "buzz", 4);
		else
			put_nbr(i);
		write(1, "\n", 1);
		i++;
	}
	return (0);
}
