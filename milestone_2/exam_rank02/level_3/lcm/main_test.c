// NE PAS RENDRE — fichier de test
#include <stdio.h>

unsigned int	lcm(unsigned int a, unsigned int b);

int	main(void)
{
	printf("%u\n", lcm(12, 18));     /* 36 */
	printf("%u\n", lcm(5, 7));       /* 35 */
	printf("%u\n", lcm(0, 5));       /* 0 */
	printf("%u\n", lcm(5, 0));       /* 0 */
	printf("%u\n", lcm(0, 0));       /* 0 */
	printf("%u\n", lcm(1, 1));       /* 1 */
	printf("%u\n", lcm(4294967295u, 4294967295u)); /* 4294967295 */
	printf("%u\n", lcm(65536, 32768));             /* 65536 */
	return (0);
}
