/*
** print_bits.c
** Auteur : jvan-ges
** Affiche les 8 bits d'un octet en binaire, sans newline finale.
*/

#include <unistd.h>

/*
** Un octet contient 8 bits. On les extrait du plus fort (bit 7) au plus
** faible (bit 0) : (octet >> i) décale le bit i en position 0, et le
** masque & 1 ne garde que ce bit. En ajoutant '0' on obtient le
** caractère '0' ou '1' à écrire.
*/
void	print_bits(unsigned char octet)
{
	int				i;
	unsigned char	bit;

	i = 8;
	while (i > 0)
	{
		i--;
		bit = ((octet >> i) & 1) + '0';
		write(1, &bit, 1);
	}
}
