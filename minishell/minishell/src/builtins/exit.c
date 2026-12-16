/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:33:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:33:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static unsigned long long	parse_digits(const char *str, int negative,
		int *valid, const char **end)
{
	unsigned long long	value;
	unsigned long long	limit;
	int					digit;

	value = 0;
	limit = 9223372036854775807ULL + negative;
	while (ft_isdigit(*str))
	{
		digit = *str - '0';
		if (value > (limit - digit) / 10)
			*valid = 0;
		value = value * 10 + digit;
		str++;
	}
	*end = str;
	return (value);
}

static int	exit_number(const char *str, int *valid)
{
	unsigned long long	value;
	int					negative;

	while (is_space(*str))
		str++;
	negative = (*str == '-');
	if (*str == '-' || *str == '+')
		str++;
	*valid = ft_isdigit(*str);
	value = parse_digits(str, negative, valid, &str);
	while (is_space(*str))
		str++;
	if (*str)
		*valid = 0;
	if (negative)
		return ((256 - (value % 256)) % 256);
	return (value % 256);
}

static int	numeric_error(t_shell *shell, const char *argument)
{
	ft_putstr_fd("minishell: exit: ", 2);
	ft_putstr_fd((char *)argument, 2);
	ft_putendl_fd(": numeric argument required", 2);
	shell->must_exit = 1;
	return (2);
}

int	builtin_exit(t_shell *shell, char **argv)
{
	int	status;
	int	valid;

	if (shell->interactive)
		ft_putendl_fd("exit", 1);
	if (!argv[1])
	{
		shell->must_exit = 1;
		return (shell->last_status);
	}
	status = exit_number(argv[1], &valid);
	if (!valid)
		return (numeric_error(shell, argv[1]));
	if (argv[2])
	{
		error_message("exit", "too many arguments");
		return (1);
	}
	shell->must_exit = 1;
	return (status);
}
