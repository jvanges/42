/*
** lcm.c
** Auteur : jvan-ges
** Retourne le plus petit commun multiple de deux entiers non signés.
*/

/*
** LCM(a, b) = a * b / PGCD(a, b). Le PGCD est calculé par l'algorithme
** d'Euclide (divisions successives). Le LCM vaut 0 si un des deux
** paramètres est nul.
*/
static unsigned int	hcf(unsigned int a, unsigned int b)
{
	unsigned int	tmp;

	while (b != 0)
	{
		tmp = b;
		b = a % b;
		a = tmp;
	}
	return (a);
}

unsigned int	lcm(unsigned int a, unsigned int b)
{
	unsigned int	div;

	if (a == 0 || b == 0)
		return (0);
	div = hcf(a, b);
	return (a / div * b);
}
