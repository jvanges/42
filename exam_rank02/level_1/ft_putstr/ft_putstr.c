/*
** ft_putstr.c
** auteur : jvan-ges
** Fonction qui affiche une chaîne de caractères sur la sortie standard.
*/

#include <unistd.h>

/*
** Écriture caractère par caractère jusqu'au '\0' final (non affiché).
*/
void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		write(1, &str[i], 1);
		i++;
	}
}
