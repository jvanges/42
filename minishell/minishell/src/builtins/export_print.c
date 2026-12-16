/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_print.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:32:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:32:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	key_compare(const char *first, const char *second)
{
	size_t	i;

	i = 0;
	while (first[i] && first[i] == second[i])
		i++;
	return ((unsigned char)first[i] - (unsigned char)second[i]);
}

static void	sort_env(t_env **array, size_t size)
{
	size_t	i;
	size_t	j;
	t_env	*tmp;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (key_compare(array[i]->key, array[j]->key) > 0)
			{
				tmp = array[i];
				array[i] = array[j];
				array[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	print_escaped(const char *value)
{
	while (*value)
	{
		if (*value == '"' || *value == '\\' || *value == '$'
			|| *value == '`')
			ft_putchar_fd('\\', 1);
		ft_putchar_fd(*value, 1);
		value++;
	}
}

static void	print_variable(t_env *env)
{
	ft_putstr_fd("declare -x ", 1);
	ft_putstr_fd(env->key, 1);
	if (env->value)
	{
		ft_putstr_fd("=\"", 1);
		print_escaped(env->value);
		ft_putchar_fd('"', 1);
	}
	ft_putchar_fd('\n', 1);
}

int	print_export(t_shell *shell)
{
	t_env	**array;
	t_env	*env;
	size_t	size;
	size_t	i;

	size = 0;
	env = shell->env;
	while (env && ++size)
		env = env->next;
	array = xmalloc(sizeof(t_env *) * (size + 1));
	env = shell->env;
	i = 0;
	while (env)
	{
		array[i++] = env;
		env = env->next;
	}
	sort_env(array, size);
	i = 0;
	while (i < size)
		print_variable(array[i++]);
	free(array);
	return (0);
}
