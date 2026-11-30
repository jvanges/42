#include <unistd.h>

int	main(int argc, char **argv)
{
	char	*s1;
	char	*s2;

	if (argc == 3)
	{
		s1 = argv[1];
		while (*s1)
		{
			s2 = argv[1];
			while (s2 < s1 && *s2 != *s1)
				s2++;
			if (s2 == s1)
			{
				s2 = argv[2];
				while (*s2 && *s2 != *s1)
					s2++;
				if (*s2)
					write(1, s1, 1);
			}
			s1++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
