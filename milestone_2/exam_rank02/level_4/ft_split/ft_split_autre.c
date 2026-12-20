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
	char	**tab;
	int		i = 0;
	int		j = 0;
	int		start_word;
	int		end_word;
	int		k;

	if (!(tab = malloc(sizeof(char *) * (count_word(str) + 1))))
		return (NULL);
	while (str[i] && is_sep(str[i])) // saute les séparateurs du début
		i++;
	while (str[i])
	{
		start_word = i; // début du mot
		while (str[i] && !is_sep(str[i]))
			i++;
		end_word = i; // juste après le mot
		if (!(tab[j] = malloc(end_word - start_word + 1)))
			return (NULL);
		k = 0;
		while (start_word < end_word)
		{
			tab[j][k] = str[start_word];
			k++;
			start_word++;
		}
		tab[j][k] = '\0';
		j++;
		while (str[i] && is_sep(str[i])) // saute les séparateurs après le mot
			i++;
	}
	tab[j] = NULL;
	return (tab);
}
