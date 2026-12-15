// NE PAS RENDRE — fichier de test
#include <stdio.h>

unsigned char	reverse_bits(unsigned char octet);

int	main(void)
{
	printf("=== reverse_bits ===\n");
	printf("reverse_bits(0)   = %u (attendu 0) %s\n",
		reverse_bits(0), reverse_bits(0) == 0 ? "OK" : "KO");
	printf("reverse_bits(1)   = %u (attendu 128) %s\n",
		reverse_bits(1), reverse_bits(1) == 128 ? "OK" : "KO");
	printf("reverse_bits(2)   = %u (attendu 64) %s\n",
		reverse_bits(2), reverse_bits(2) == 64 ? "OK" : "KO");
	printf("reverse_bits(0x26)= %u (0010 0110 -> 0110 0100 = 100) %s\n",
		reverse_bits(0x26), reverse_bits(0x26) == 0x64 ? "OK" : "KO");
	printf("reverse_bits(255) = %u (attendu 255) %s\n",
		reverse_bits(255), reverse_bits(255) == 255 ? "OK" : "KO");
	return (0);
}
