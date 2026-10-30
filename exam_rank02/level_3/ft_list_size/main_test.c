// NE PAS RENDRE — fichier de test
#include <stdio.h>
#include "ft_list.h"

int		ft_list_size(t_list *begin_list);

int	main(void)
{
	t_list	a;
	t_list	b;
	t_list	c;

	// construction manuelle d'une liste de 3 maillons
	a.next = &b;
	a.data = "a";
	b.next = &c;
	b.data = "b";
	c.next = 0;
	c.data = "c";
	printf("%d\n", ft_list_size(&a)); // 3
	printf("%d\n", ft_list_size(&c)); // 1
	printf("%d\n", ft_list_size(0));  // 0
	return (0);
}
