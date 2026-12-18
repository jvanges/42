/*
** ft_split_lisible.c
** Auteur : jvan-ges
** Version lisible de ft_split, avec copie des mots directement dans ft_split.
*/

#include <stdlib.h>

int	is_sep(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

int	count_word(char *str)
{
	int	i = 0;
	int	count = 0;

	while (str[i])
	{
		if (!is_sep(str[i]) && (i == 0 || is_sep(str[i - 1])))
			count++;
		i++;
	}
	return (count);
}

char	**ft_split(char *str)
{
	char	**tab = malloc(sizeof(char *) * (count_word(str) + 1));
	int		i = 0;
	int		j = 0;

	if (!tab)
		return (NULL);
	while (str[i])
	{
		while (str[i] && is_sep(str[i])) // sauter les séparateurs
			i++;
		int start = i; // début du mot
		while (str[i] && !is_sep(str[i])) // chercher la fin
			i++;
		int end = i; // juste après le mot
		if (end > start)
		{
			tab[j] = malloc(end - start + 1);
			if (!tab[j])
				return (NULL);
			int k = 0;
			while (start < end)
			{
				tab[j][k] = str[start]; // copier une lettre
				k++;
				start++;
			}
			tab[j][k] = '\0'; // fermer le mot
			j++; // mot suivant
		}
	}
	tab[j] = NULL; // fermer le tableau
	return (tab);
}
