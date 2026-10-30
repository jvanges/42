// NE PAS RENDRE — fichier de test
// Tests de flood_fill : exemple officiel du sujet + zone pleine + coin.
#include <stdlib.h>
#include <stdio.h>
#include "flood_fill.h"

char	**make_area(char **zone, t_point size)
{
	char	**new;

	new = malloc(sizeof(char *) * size.y);
	for (int i = 0; i < size.y; ++i)
	{
		new[i] = malloc(size.x + 1);
		for (int j = 0; j < size.x; ++j)
			new[i][j] = zone[i][j];
		new[i][size.x] = '\0';
	}
	return (new);
}

void	free_area(char **area, t_point size)
{
	for (int i = 0; i < size.y; ++i)
		free(area[i]);
	free(area);
}

void	print_area(char **area, t_point size)
{
	for (int i = 0; i < size.y; ++i)
		printf("%s\n", area[i]);
	printf("\n");
}

int	main(void)
{
	t_point	size = {8, 5};
	char	*zone[] = {
		"11111111",
		"10001001",
		"10010001",
		"10110001",
		"11100001",
	};
	char	**area;

	printf("--- Exemple du sujet (begin = {7, 4}) ---\n");
	area = make_area(zone, size);
	print_area(area, size);
	flood_fill(area, size, (t_point){7, 4});
	print_area(area, size);
	free_area(area, size);

	printf("--- Zone entièrement remplie (begin = {0, 0}) ---\n");
	size = (t_point){3, 2};
	char	*zone2[] = {"aaa", "aaa"};
	area = make_area(zone2, size);
	flood_fill(area, size, (t_point){0, 0});
	print_area(area, size);
	free_area(area, size);

	printf("--- Pas de remplissage en diagonale ---\n");
	size = (t_point){3, 3};
	char	*zone3[] = {"0x0", "x0x", "0x0"};
	area = make_area(zone3, size);
	flood_fill(area, size, (t_point){0, 0});
	print_area(area, size);
	free_area(area, size);
	return (0);
}
