/*
** ft_swap.c
** auteur : jvan-ges
** Fonction qui échange le contenu de deux entiers passés par adresse.
*/

/*
** Échange classique : on sauvegarde *a dans une variable temporaire
** avant de l'écraser, sinon la valeur serait perdue.
*/
void	ft_swap(int *a, int *b)
{
	int	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}
