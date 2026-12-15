/*
** last_word_explicite.c
** Auteur : jvan-ges
** Affiche le dernier mot de la chaîne passée en argument (programme).
** Un mot est délimité par des espaces/tabulations ou les bornes de la chaîne.
*/

#include <unistd.h>

/*
** On part de la fin de la chaîne : on recule d'abord au-delà des
** espaces/tabs terminaux, ce qui donne end_word (indice du dernier
** caractère du mot). On recule ensuite jusqu'au début du mot : start_word
** est l'indice du premier caractère. Si la chaîne ne contient que des
** espaces/tabs, start_word > end_word et rien n'est écrit.
*/
static void	print_last_word(char *str)
{
	int	i = 0;
	int	start_word;
	int	end_word;

	while (str[i])
		i++;
	i--;
	while (i >= 0 && (str[i] == ' ' || str[i] == '\t'))
		i--;
	end_word = i;
	while (i >= 0 && str[i] != ' ' && str[i] != '\t')
		i--;
	start_word = i + 1;
	while (start_word <= end_word)
	{
		write(1, &str[start_word], 1);
		start_word++;
	}
}

int	main(int argc, char **argv)
{
	if (argc == 2)
		print_last_word(argv[1]);
	write(1, "\n", 1);
	return (0);
}
