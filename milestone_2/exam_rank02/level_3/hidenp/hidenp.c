/*
** hidenp.c
** Auteur : jvan-ges
** Affiche 1 si s1 est cachée dans s2 (sous-séquence), 0 sinon.
*/

#include <unistd.h>

/*
** s1 est cachée dans s2 si on retrouve chaque caractère de s1 dans s2,
** dans le même ordre. s1 avance uniquement lorsqu'un caractère correspond.
*/
static int	is_hidden(const char *s1, const char *s2)
{
	while (*s1 && *s2)
	{
		if (*s1 == *s2)
			s1++;
		s2++;
	}
	return (*s1 == '\0');
}

/*
** Si le nombre d'arguments est incorrect, seul un retour à la ligne est
** affiché.
*/
int	main(int argc, char **argv)
{
	if (argc == 3)
	{
		if (is_hidden(argv[1], argv[2]))
			write(1, "1", 1);
		else
			write(1, "0", 1);
	}
	write(1, "\n", 1);
	return (0);
}
