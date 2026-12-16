/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:26:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:26:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*new_env(const char *key, const char *value, int has_value)
{
	t_env	*env;

	env = xmalloc(sizeof(t_env));
	env->key = xstrdup(key);
	env->value = NULL;
	if (has_value)
		env->value = xstrdup(value);
	env->next = NULL;
	return (env);
}

static void	import_variable(t_shell *shell, const char *variable)
{
	char	*equals;
	char	*key;

	equals = ft_strchr(variable, '=');
	if (!equals)
	{
		env_set(shell, variable, NULL, 0);
		return ;
	}
	key = ft_substr(variable, 0, equals - variable);
	env_set(shell, key, equals + 1, 1);
	free(key);
}

t_env	*env_init(char **envp)
{
	t_shell	shell;
	char	*cwd;

	shell.env = NULL;
	while (envp && *envp)
	{
		import_variable(&shell, *envp);
		envp++;
	}
	if (!env_get(shell.env, "PWD"))
	{
		cwd = getcwd(NULL, 0);
		if (cwd)
		{
			env_set(&shell, "PWD", cwd, 1);
			free(cwd);
		}
	}
	return (shell.env);
}

static size_t	exported_count(t_env *env)
{
	size_t	count;

	count = 0;
	while (env)
	{
		if (env->value)
			count++;
		env = env->next;
	}
	return (count);
}

char	**env_to_array(t_env *env)
{
	char	**array;
	char	*tmp;
	size_t	i;

	array = xmalloc(sizeof(char *) * (exported_count(env) + 1));
	i = 0;
	while (env)
	{
		if (env->value)
		{
			tmp = xstrjoin(env->key, "=");
			array[i] = xstrjoin(tmp, env->value);
			free(tmp);
			i++;
		}
		env = env->next;
	}
	array[i] = NULL;
	return (array);
}
