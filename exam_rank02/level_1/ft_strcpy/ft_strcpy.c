/*
** ft_strcpy.c
** auteur : jvan-ges
** Fonction qui reproduit le comportement de strcpy (man strcpy).
*/

/*
** Copie caractère par caractère de s2 vers s1, '\0' final compris.
** La fonction retourne s1 comme le strcpy de la libc.
** Le destinataire s1 doit être assez grand pour recevoir s2.
*/
char	*ft_strcpy(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s2[i] != '\0')
	{
		s1[i] = s2[i];
		i++;
	}
	s1[i] = '\0';
	return (s1);
}
