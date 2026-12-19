/*
** str_capitalizer_compact.c
** Auteur : jvan-ges
** Version compacte de str_capitalizer, sans variable temporaire.
*/

#include <unistd.h>

/*
** La chaîne est modifiée directement. Le premier caractère est mis en
** majuscule s'il s'agit d'une lettre. Ensuite, chaque majuscule est d'abord
** convertie en minuscule, puis si le caractère précédent est un espace ou une
** tabulation, la lettre est convertie en majuscule.
*/
void str_cap_compact(char *str)
{
if (*str >= 'a' && *str <= 'z')
*str -= 32;
while (*str)
{
write(1, str, 1);
str++;
if (*str >= 'A' && *str <= 'Z')
*str += 32;
if ((str[-1] == ' ' || str[-1] == '\t') && *str >= 'a' && *str <= 'z')
*str -= 32;
}
}

/* Chaque argument est suivi d'un retour à la ligne, même sans paramètre. */
int main(int argc, char **argv)
{
int i = 1;

while (i < argc)
{
str_cap_compact(argv[i]);
write(1, "\n", 1);
i++;
}
if (argc == 1)
write(1, "\n", 1);
return (0);
}
