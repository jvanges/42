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
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
}
