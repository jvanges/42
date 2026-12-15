int	max(int *tab, unsigned int len)
{
	int				result = 0;
	unsigned int	i = 1;

	if (len > 0)
		result = tab[0];
	while (i < len)
	{
		if (tab[i] > result)
			result = tab[i];
		i++;
	}
	return (result);
}
