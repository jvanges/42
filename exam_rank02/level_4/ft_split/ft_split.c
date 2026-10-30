/*
** ft_split.c
** Auteur : jvan-ges
** Découpe une chaîne en mots (séparateurs : espace, tab, '\n'), tableau NULL-terminé.
*/

#include <stdlib.h>

/*
** Un séparateur est un espace, une tabulation ou un retour à la ligne.
*/
static int	is_sep(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

/*
** Compte les mots : un mot commence à chaque fois qu'un caractère non
** séparateur suit un séparateur ou le début de la chaîne.
*/
static int	count_words(char *str)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (str[i])
	{
		while (str[i] && is_sep(str[i]))
			i++;
		if (str[i])
		{
			count++;
			while (str[i] && !is_sep(str[i]))
				i++;
		}
	}
	return (count);
}

/*
** Duplique la portion str[start..end[ dans une nouvelle chaîne allouée.
*/
static char	*word_dup(char *str, int start, int end)
{
	char	*word;
	int		i;

	word = (char *)malloc(sizeof(char) * (end - start + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (start < end)
		word[i++] = str[start++];
	word[i] = '\0';
	return (word);
}

/*
** On alloue count_words + 1 pointeurs, puis on re-parcourt la chaîne :
** à chaque mot on mémorise son début, on avance à sa fin, et on le
** duplique. Le tableau est terminé par un pointeur NULL.
*/
char	**ft_split(char *str)
{
	char	**tab;
	int		i;
	int		j;
	int		start;

	tab = (char **)malloc(sizeof(char *) * (count_words(str) + 1));
	if (!tab)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		while (str[i] && is_sep(str[i]))
			i++;
		start = i;
		while (str[i] && !is_sep(str[i]))
			i++;
		if (i > start)
			tab[j++] = word_dup(str, start, i);
	}
	tab[j] = NULL;
	return (tab);
}
