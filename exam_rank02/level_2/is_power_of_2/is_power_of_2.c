/*
** is_power_of_2.c
** Auteur : jvan-ges
** Renvoie 1 si n est une puissance de 2, 0 sinon.
*/

/*
** Astuce binaire : une puissance de 2 s'écrit avec un seul bit à 1
** (1, 10, 100, 1000...). Or n & (n - 1) supprime le bit à 1 le plus bas :
** le résultat vaut donc 0 si et seulement si n n'avait qu'un seul bit.
** Il faut exclure 0 (qui vérifierait "n & (n-1) == 0" sans être une
** puissance de 2). Les négatifs passés au paramètre unsigned donnent de
** grandes valeurs qui ne sont pas des puissances de 2, sauf cas tordu.
*/
int	is_power_of_2(unsigned int n)
{
	if (n == 0)
		return (0);
	return ((n & (n - 1)) == 0);
}
