/*
** swap_bits.c
** Auteur : jvan-ges
** Échange les deux moitiés (quartets) d'un octet et renvoie le résultat.
*/

/*
** L'octet se décompose en deux quartets de 4 bits : octet >> 4 fait
** descendre le quartet haut en position basse, et octet << 4 fait monter
** le quartet bas (le type unsigned char tronque les bits qui dépassent
** lors de l'affectation). Le OU binaire réunit les deux moitiés échangées.
*/
unsigned char	swap_bits(unsigned char octet)
{
	return ((octet >> 4) | (octet << 4));
}
