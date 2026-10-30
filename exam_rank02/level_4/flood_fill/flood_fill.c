/*
** flood_fill.c
** Auteur : jvan-ges
** Remplit par 'F' la zone de même caractère contenant le point de départ.
*/

#include "flood_fill.h"

/*
** Fonction récursive : si la case est hors des limites du tableau ou ne
** contient pas le caractère de la zone (target), on s'arrête. Sinon on la
** marque avec 'F' puis on propage dans les 4 directions cardinales
** (la diagonale n'est PAS remplie).
*/
static void	fill_zone(char **tab, t_point size, t_point cur, char target)
{
	if (cur.x < 0 || cur.x >= size.x || cur.y < 0 || cur.y >= size.y)
		return ;
	if (tab[cur.y][cur.x] != target)
		return ;
	tab[cur.y][cur.x] = 'F';
	fill_zone(tab, size, (t_point){cur.x - 1, cur.y}, target);
	fill_zone(tab, size, (t_point){cur.x + 1, cur.y}, target);
	fill_zone(tab, size, (t_point){cur.x, cur.y - 1}, target);
	fill_zone(tab, size, (t_point){cur.x, cur.y + 1}, target);
}

/*
** Point d'entrée : on lit le caractère du point de départ AVANT de lancer
** la récursion, car c'est lui qui définit la zone à remplir.
*/
void	flood_fill(char **tab, t_point size, t_point begin)
{
	char	target;

	target = tab[begin.y][begin.x];
	fill_zone(tab, size, begin, target);
}
