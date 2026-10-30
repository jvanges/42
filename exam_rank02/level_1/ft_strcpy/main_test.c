// NE PAS RENDRE — fichier de test

#include <stdio.h>
#include <string.h>

char	*ft_strcpy(char *s1, char *s2);

/*
** On compare à chaque fois avec le strcpy de la libc
** et on vérifie aussi que la valeur de retour est bien s1.
*/
int	main(void)
{
	char	dst1[64];
	char	dst2[64];
	char	*ret;

	ret = ft_strcpy(dst1, "Hello, 42!");
	strcpy(dst2, "Hello, 42!");
	printf("cas normal    : %s\n",
		(!strcmp(dst1, dst2) && ret == dst1) ? "OK" : "KO");
	ret = ft_strcpy(dst1, "");
	strcpy(dst2, "");
	printf("chaîne vide   : %s\n",
		(!strcmp(dst1, dst2) && ret == dst1) ? "OK" : "KO");
	ret = ft_strcpy(dst1, "un seul mot avec      espaces\ttabs");
	strcpy(dst2, "un seul mot avec      espaces\ttabs");
	printf("espaces/tabs  : %s\n",
		(!strcmp(dst1, dst2) && ret == dst1) ? "OK" : "KO");
	ret = ft_strcpy(dst1, "a");
	strcpy(dst2, "a");
	printf("un caractère  : %s\n",
		(!strcmp(dst1, dst2) && ret == dst1) ? "OK" : "KO");
	return (0);
}
