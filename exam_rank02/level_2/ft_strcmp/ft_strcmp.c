/*
** ft_strcmp.c
** Auteur : jvan-ges
** Reproduit le comportement de strcmp (man strcmp).
*/

/*
** On avance tant que les deux caractères sont identiques et non nuls.
** À la sortie de boucle, la différence des deux caractères courants donne
** le signe de la comparaison (0 si égalité, y compris sur le '\0' final).
** La comparaison se fait en unsigned char comme le précise le man.
*/
int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
