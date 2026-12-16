/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:31:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:31:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	invalid_identifier(const char *argument)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd((char *)argument, 2);
	ft_putendl_fd("': not a valid identifier", 2);
}

static int	export_one(t_shell *shell, char *argument)
{
	char	*equals;
	char	*key;

	equals = ft_strchr(argument, '=');
	if (equals)
		key = ft_substr(argument, 0, equals - argument);
	else
		key = xstrdup(argument);
	if (!is_identifier(key))
	{
		invalid_identifier(argument);
		free(key);
		return (1);
	}
	if (equals)
		env_set(shell, key, equals + 1, 1);
	else
		env_set(shell, key, NULL, 0);
	free(key);
	return (0);
}

int	builtin_export(t_shell *shell, char **argv)
{
	int		status;
	size_t	i;

	if (!argv[1])
		return (print_export(shell));
	status = 0;
	i = 1;
	while (argv[i])
	{
		if (export_one(shell, argv[i]))
			status = 1;
		i++;
	}
	return (status);
}
