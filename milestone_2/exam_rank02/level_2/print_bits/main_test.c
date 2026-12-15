// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include <unistd.h>

void	print_bits(unsigned char octet);

static void	test(const char *attendu, unsigned char octet)
{
	printf("|%s| : |", attendu);
	fflush(stdout);
	print_bits(octet);
	write(1, "|\n", 2);
}

int	main(void)
{
	printf("=== print_bits (attendu à gauche, obtenu à droite) ===\n");
	fflush(stdout);
	test("00000000", 0);
	test("00000001", 1);
	test("00000010", 2);
	test("01000010", 0x42);
	test("11111111", 255);
	test("10000000", 128);
	return (0);
}
