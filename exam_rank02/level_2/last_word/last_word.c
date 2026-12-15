/*
** last_word.c
** Auteur : jvan-ges
** Affiche le dernier mot de la chaîne passée en argument (programme).
** Un mot est délimité par des espaces/tabulations ou les bornes de la chaîne.
*/

#include <unistd.h>

/*
** On part de la fin de la chaîne : on recule d'abord au-delà des
** espaces/tabs terminaux pour marquer la fin du dernier mot, puis on
** recule encore jusqu'au début de ce mot. Il ne reste qu'à afficher
** les caractères entre ces deux bornes. Si la chaîne ne contient que
** des espaces/tabs, les bornes se croisent et rien n'est écrit.
*/
static void	print_last_word(char *str)
{
	int	i = 0;
	int	end;

	while (str[i])
		i++;
	i--;
	while (i >= 0 && (str[i] == ' ' || str[i] == '\t'))
		i--;
	end = i;
	while (i >= 0 && str[i] != ' ' && str[i] != '\t')
		i--;
	i++;
	while (i <= end)
		write(1, &str[i++], 1);
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		print_last_word(argv[1]);
	write(1, "\n", 1);
	return (0);
}
