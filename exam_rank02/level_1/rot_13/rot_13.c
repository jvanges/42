/*
** rot_13.c
** auteur : jvan-ges
** Programme qui remplace chaque lettre de son argument par la lettre
** située 13 rangs plus loin dans l'alphabet (chiffrement ROT13).
*/

#include <unistd.h>

/*
** Pour chaque lettre : on ramène sa valeur sur 0-25, on ajoute 13,
** on prend le modulo 26 (pour boucler de 'z' vers 'm'), puis on
** rebascule dans la bonne casse. Les autres caractères sont inchangés.
** On écrit dans un caractère temporaire pour ne pas modifier l'argument.
*/
static void	rot_13(char *str)
{
	char	c;
	int		i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			c = (str[i] - 'a' + 13) % 26 + 'a';
		else if (str[i] >= 'A' && str[i] <= 'Z')
			c = (str[i] - 'A' + 13) % 26 + 'A';
		else
			c = str[i];
		write(1, &c, 1);
		i++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		rot_13(argv[1]);
	write(1, "\n", 1);
	return (0);
}
