int	ft_atoi_base(const char *str, int str_base)
{
	const char	*lower = "0123456789abcdef";
	const char	*upper = "0123456789ABCDEF";
	long		res = 0;
	int			sign = 1;
	int			digit;

	if (str_base < 2 || str_base > 16)
		return (0);
	while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str)
	{
		digit = 0;
		while (digit < str_base
			&& *str != lower[digit]
			&& *str != upper[digit])
			digit++;
		if (digit == str_base)
			return (res * sign);
		res = res * str_base + digit;
		str++;
	}
	return (res * sign);
}
