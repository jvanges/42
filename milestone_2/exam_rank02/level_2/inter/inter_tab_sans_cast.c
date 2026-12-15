#include <unistd.h>

void	inter(char *a, char *b)
{
	int				i = 0;
	int				tab[256] = {0};
	unsigned char	c;

	while (b[i])
	{
		c = b[i];
		tab[c] = 1;
		i++;
	}
	i = 0;
	while (a[i])
	{
		c = a[i];
		if (tab[c] != 0)
		{
			write(1, &a[i], 1);
			tab[c] = 0;
		}
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 3)
		inter(argv[1], argv[2]);
	write(1, "\n", 1);
	return (0);
}
