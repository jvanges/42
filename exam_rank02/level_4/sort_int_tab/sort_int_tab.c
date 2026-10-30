/*
** sort_int_tab.c
** Auteur : jvan-ges
** Trie sur place un tableau de int dans l'ordre croissant (doublons gardés).
*/

/*
** Tri à bulles : on compare les cases adjacentes ; si elles sont dans le
** mauvais ordre on les échange et on repart du début. Le tri s'arrête
** quand un parcours complet ne fait aucun échange (doublons préservés
** car l'inégalité est stricte).
*/
void	sort_int_tab(int *tab, unsigned int size)
{
	unsigned int	i;
	int				tmp;

	i = 0;
	while (i + 1 < size)
	{
		if (tab[i] > tab[i + 1])
		{
			tmp = tab[i];
			tab[i] = tab[i + 1];
			tab[i + 1] = tmp;
			i = 0;
		}
		else
			i++;
	}
}
