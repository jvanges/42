/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:25:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:25:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	same_key(const char *first, const char *second)
{
	size_t	len;

	len = ft_strlen(first);
	return (ft_strlen(second) == len && !ft_strncmp(first, second, len));
}

char	*env_get(t_env *env, const char *key)
{
	while (env)
	{
		if (same_key(env->key, key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

int	env_set(t_shell *shell, const char *key, const char *value, int has_value)
{
	t_env	*env;
	t_env	*last;

	env = shell->env;
	last = NULL;
	while (env)
	{
		if (same_key(env->key, key))
		{
			if (has_value)
			{
				free(env->value);
				env->value = xstrdup(value);
			}
			return (0);
		}
		last = env;
		env = env->next;
	}
	env = new_env(key, value, has_value);
	if (last)
		last->next = env;
	else
		shell->env = env;
	return (0);
}

void	env_unset(t_shell *shell, const char *key)
{
	t_env	**current;
	t_env	*remove;

	current = &shell->env;
	while (*current)
	{
		if (same_key((*current)->key, key))
		{
			remove = *current;
			*current = remove->next;
			free(remove->key);
			free(remove->value);
			free(remove);
			return ;
		}
		current = &(*current)->next;
	}
}

void	free_env(t_env *env)
{
	t_env	*next;

	while (env)
	{
		next = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = next;
	}
}
