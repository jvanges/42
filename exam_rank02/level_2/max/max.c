/*
** max.c
** Auteur : jvan-ges
** Renvoie le plus grand entier d'un tableau, 0 si le tableau est vide.
*/

/*
** On initialise le maximum avec le premier élément, puis on balaie le
** reste du tableau en gardant la plus grande valeur rencontrée.
** Attention au cas len == 0 : accéder à tab[0] serait indéfini, on
** renvoie 0 comme le demande le sujet.
*/
int	max(int *tab, unsigned int len)
{
	int				result = tab[0];
	unsigned int	i = 1;

	if (len == 0)
		return (0);
	while (i < len)
	{
		if (tab[i] > result)
			result = tab[i];
		i++;
	}
	return (result);
}
