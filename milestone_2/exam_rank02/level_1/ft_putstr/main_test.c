// NE PAS RENDRE — fichier de test

#include <stdio.h>

void	ft_putstr(char *str);

/*
** fflush avant chaque appel : printf passe par un buffer alors que
** ft_putstr écrit directement, sinon les deux sorties se mélangent.
*/
int	main(void)
{
	printf("[attendu  ] Hello, 42! puis <FIN>\n");
	printf("[obtenu   ] ");
	fflush(stdout);
	ft_putstr("Hello, 42!");
	printf(" puis <FIN>\n");
	printf("[attendu  ] <FIN> (chaîne vide : rien ne s'affiche)\n");
	printf("[obtenu   ] ");
	fflush(stdout);
	ft_putstr("");
	printf("<FIN>\n");
	printf("[attendu  ] espaces : a b c puis <FIN>\n");
	printf("[obtenu   ] ");
	fflush(stdout);
	ft_putstr("espaces : a b c");
	printf(" puis <FIN>\n");
	return (0);
}
