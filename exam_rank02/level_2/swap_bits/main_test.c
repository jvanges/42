// NE PAS RENDRE — fichier de test
#include <stdio.h>

unsigned char	swap_bits(unsigned char octet);

int	main(void)
{
	printf("=== swap_bits ===\n");
	printf("swap_bits(0)    = %u (attendu 0) %s\n",
		swap_bits(0), swap_bits(0) == 0 ? "OK" : "KO");
	printf("swap_bits(0x41) = %u (0100 0001 -> 0001 0100 = 20) %s\n",
		swap_bits(0x41), swap_bits(0x41) == 0x14 ? "OK" : "KO");
	printf("swap_bits(0x53) = %u (0101 0011 -> 0011 0101 = 53) %s\n",
		swap_bits(0x53), swap_bits(0x53) == 0x35 ? "OK" : "KO");
	printf("swap_bits(255)  = %u (attendu 255) %s\n",
		swap_bits(255), swap_bits(255) == 255 ? "OK" : "KO");
	printf("swap_bits(1)    = %u (attendu 16) %s\n",
		swap_bits(1), swap_bits(1) == 16 ? "OK" : "KO");
	return (0);
}
