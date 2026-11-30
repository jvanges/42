#include <unistd.h>

int	main(int argc, char **argv)
{
	int	uppercase = 0;

	if (argc == 2)
	{
		while (argv[1][0])
		{
			if (argv[1][0] == '_')
				uppercase = 1;
			else
			{
				if (uppercase && argv[1][0] >= 'a' && argv[1][0] <= 'z')
					argv[1][0] -= 32;
				uppercase = 0;
				write(1, argv[1], 1);
			}
			argv[1]++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
