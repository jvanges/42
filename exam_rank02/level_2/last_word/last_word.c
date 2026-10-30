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
** des espaces/tabs, start dépasse end et rien n'est écrit.
*/
int	main(int argc, char **argv)
{
	int	i;
	int	end;

	if (argc == 2)
	{
		i = 0;
		while (argv[1][i])
			i++;
		i--;
		while (i >= 0 && (argv[1][i] == ' ' || argv[1][i] == '\t'))
			i--;
		end = i;
		while (i >= 0 && argv[1][i] != ' ' && argv[1][i] != '\t')
			i--;
		i++;
		while (i <= end)
		{
			write(1, &argv[1][i], 1);
			i++;
		}
	}
	write(1, "\n", 1);
	return (0);
}
