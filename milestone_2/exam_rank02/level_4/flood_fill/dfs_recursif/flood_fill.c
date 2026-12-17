/*
** flood_fill.c
** Auteur : jvan-ges
** Parcours en profondeur récursif dans les quatre directions cardinales.
*/

#include "../flood_fill.h"

static void	remplir_zone(char **tab, t_point size, t_point cur, char cible)
{
	if (cur.x < 0 || cur.x >= size.x || cur.y < 0 || cur.y >= size.y)
		return ;
	if (cible == 'F' || tab[cur.y][cur.x] != cible)
		return ;
	tab[cur.y][cur.x] = 'F';
	remplir_zone(tab, size, (t_point){cur.x - 1, cur.y}, cible);
	remplir_zone(tab, size, (t_point){cur.x + 1, cur.y}, cible);
	remplir_zone(tab, size, (t_point){cur.x, cur.y - 1}, cible);
	remplir_zone(tab, size, (t_point){cur.x, cur.y + 1}, cible);
}

void	flood_fill(char **tab, t_point size, t_point begin)
{
	remplir_zone(tab, size, begin, tab[begin.y][begin.x]);
}
