/*
** is_power_of_2_explicite.c
** Auteur : jvan-ges
** Renvoie 1 si n est une puissance de 2, 0 sinon.
*/

/*
** On divise n par 2 tant qu'il est pair. S'il reste 1, la valeur initiale
** était une puissance de 2. Le cas 0 est exclu avant la boucle.
*/
int	is_power_of_2(unsigned int n)
{
	if (n == 0)
		return (0);
	while (n % 2 == 0)
		n = n / 2;
	if (n == 1)
		return (1);
	return (0);
}
