/*
** ft_strlen.c
** auteur : jvan-ges
** Fonction qui retourne la longueur d'une chaîne de caractères.
*/

/*
** Comptage simple : on avance tant que le caractère n'est pas '\0'
** (le '\0' final n'est pas compté, comme le strlen de la libc).
*/
int	ft_strlen(char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}
