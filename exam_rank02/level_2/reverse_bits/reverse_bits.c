/*
** reverse_bits.c
** Auteur : jvan-ges
** Inverse l'ordre des 8 bits d'un octet et renvoie le résultat.
*/

/*
** On reconstruit un octet en lisant les bits de l'octet source du plus
** faible au plus fort (octet & 1, puis décalage à droite) tout en
** décalant le résultat à gauche à chaque étape : le bit lu en premier
** (bit 0) finit en position 7, et ainsi de suite. Après 8 itérations,
** l'octet résultat est le miroir binaire de l'octet d'origine.
*/
unsigned char	reverse_bits(unsigned char octet)
{
	unsigned char	result;
	int				i;

	result = 0;
	i = 0;
	while (i < 8)
	{
		result = (result << 1) | (octet & 1);
		octet = octet >> 1;
		i++;
	}
	return (result);
}
