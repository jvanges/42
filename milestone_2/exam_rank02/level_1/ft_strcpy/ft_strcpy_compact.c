/*
** ft_strcpy_compact.c
** auteur : jvan-ges
** Version compacte de ft_strcpy, fournie en plus de la version principale.
*/

char	*ft_strcpy(char *s1, char *s2)
{
	char	*dest = s1;

	while ((*s1++ = *s2++));
	return (dest);
}
