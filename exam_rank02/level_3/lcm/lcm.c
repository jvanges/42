/*
** lcm.c
** Auteur : jvan-ges
** Retourne le plus petit commun multiple de deux entiers non signés.
*/

/*
** LCM(a, b) = a * b / PGCD(a, b). Les valeurs initiales sont conservées
** dans x et y, tandis que l'algorithme d'Euclide laisse le PGCD dans a.
** La division est effectuée avant la multiplication. Le LCM vaut 0 si un
** des deux paramètres est nul.
*/
unsigned int	lcm(unsigned int a, unsigned int b)
{
	unsigned int	tmp;
	unsigned int	x;
	unsigned int	y;

	if (a == 0 || b == 0)
		return (0);
	x = a;
	y = b;
	while (b)
	{
		tmp = b;
		b = a % b;
		a = tmp;
	}
	return (x / a * y);
}
