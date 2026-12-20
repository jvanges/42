/*
** ft_atoi_base_ultra_explicite.c
** Auteur : jvan-ges
** Convertit une chaîne écrite dans une base de 2 à 16 en entier décimal.
*/

/*
** Principe général :
** 1. Vérifier que la base demandée est valide.
** 2. Ignorer les espaces placés avant le nombre.
** 3. Mémoriser le signe éventuel, puis avancer d'un caractère.
** 4. Lire les chiffres un par un et chercher leur valeur dans les tables.
** 5. Construire le résultat avec : res = res * str_base + index.
** 6. S'arrêter au premier caractère qui n'appartient pas à la base.
*/
int	ft_atoi_base(const char *str, int str_base)
{
	/* Chaque position correspond à la valeur du chiffre : lower[10] vaut 'a'. */
	char	lower[17] = "0123456789abcdef";
	/* La seconde table permet d'accepter aussi les lettres majuscules. */
	char	upper[17] = "0123456789ABCDEF";
	/* long limite les dépassements pendant le calcul avant le retour en int. */
	long	res = 0;
	/* sign vaut 1 pour un nombre positif et -1 pour un nombre négatif. */
	int		sign = 1;
	/* index contiendra la valeur décimale du caractère actuellement lu. */
	int		index = 0;

	/* Les conversions ne sont définies ici que pour les bases 2 à 16. */
	if (str_base < 2 || str_base > 16)
		return (0);
	/* On avance tant que le caractère est une espace ou un autre blanc ASCII. */
	while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
		str++;
	/* Un seul signe est accepté, uniquement après les blancs initiaux. */
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		/* Dans les deux cas, on passe au premier chiffre après le signe. */
		str++;
	}
	/*
	** On continue si la chaîne n'est pas terminée et si le caractère précédent
	** était valide. Après un caractère invalide, index vaut str_base : stop.
	*/
	while (*str && index != str_base)
	{
		/* La recherche de chaque nouveau caractère recommence à la valeur 0. */
		index = 0;
		/*
		** Tant qu'aucun chiffre ne correspond dans lower ou upper, on avance.
		** La condition index < str_base évite de lire au-delà de la base.
		*/
		while (index < str_base && *str != lower[index] && *str != upper[index])
			index++;
		/* Si index == str_base, aucun chiffre valide n'a été trouvé. */
		if (index != str_base)
		{
			/*
			** Les chiffres déjà lus sont décalés d'un rang en multipliant par
			** la base, puis la valeur du nouveau chiffre leur est ajoutée.
			** Exemple en base 16 : 0x12 devient 0 * 16 + 1, puis 1 * 16 + 2.
			*/
			res = res * str_base + index;
			/* Le chiffre est traité : on passe au caractère suivant. */
			str++;
		}
	}
	/* La multiplication par sign applique enfin le signe mémorisé au départ. */
	return (res * sign);
}
