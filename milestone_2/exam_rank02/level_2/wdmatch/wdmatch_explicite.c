#include <unistd.h>

static void	wdmatch(char *word, char *source)
{
	int	i = 0;
	int	j = 0;

	while (word[i] && source[j])
	{
		if (word[i] == source[j])
			i++;
		j++;
	}
	if (word[i] == '\0')
	{
		i = 0;
		while (word[i])
		{
			write(1, &word[i], 1);
			i++;
		}
	}
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		wdmatch(argv[1], argv[2]);
	write(1, "\n", 1);
	return (0);
}
