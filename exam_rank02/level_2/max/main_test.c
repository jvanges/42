// NE PAS RENDRE — fichier de test
#include <stdio.h>

int	max(int *tab, unsigned int len);

int	main(void)
{
	int	t1[] = {2, 0, 1, 4, 4, 763, 2937};
	int	t2[] = {-5, -1, -42};
	int	t3[] = {7};
	int	t4[] = {-2147483648, 2147483647, 0};

	printf("=== max ===\n");
	printf("max({2,0,1,4,4,763,2937}, 7) = %d (attendu 2937) %s\n",
		max(t1, 7), max(t1, 7) == 2937 ? "OK" : "KO");
	printf("max({-5,-1,-42}, 3) = %d (attendu -1) %s\n",
		max(t2, 3), max(t2, 3) == -1 ? "OK" : "KO");
	printf("max({7}, 1) = %d (attendu 7) %s\n",
		max(t3, 1), max(t3, 1) == 7 ? "OK" : "KO");
	printf("max({INT_MIN,INT_MAX,0}, 3) = %d (attendu 2147483647) %s\n",
		max(t4, 3), max(t4, 3) == 2147483647 ? "OK" : "KO");
	printf("max(t1, 0) = %d (attendu 0) %s\n",
		max(t1, 0), max(t1, 0) == 0 ? "OK" : "KO");
	return (0);
}
