/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:22:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:22:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	variable_length(const char *str)
{
	size_t	len;

	if (str[1] == '?' || ft_isdigit(str[1]))
		return (1);
	if (!ft_isalpha(str[1]) && str[1] != '_')
		return (0);
	len = 1;
	while (ft_isalnum(str[len + 1]) || str[len + 1] == '_')
		len++;
	return (len);
}

static void	append_status(t_shell *shell, t_builder *builder, int split)
{
	char	*status;

	status = ft_itoa(shell->last_status);
	if (!status)
	{
		error_message("malloc", "memory allocation failed");
		exit(2);
	}
	builder_string(builder, status, split);
	free(status);
}

static size_t	expand_dollar(t_shell *shell, t_builder *builder,
		const char *str, int quoted)
{
	size_t	len;
	char	*key;
	char	*value;

	len = variable_length(str);
	if (!len)
	{
		builder_char(builder, '$');
		return (1);
	}
	if (str[1] == '?')
		append_status(shell, builder, !quoted);
	else if (!ft_isdigit(str[1]))
	{
		key = ft_substr(str, 1, len);
		value = env_get(shell->env, key);
		if (value)
			builder_string(builder, value, !quoted);
		free(key);
	}
	return (len + 1);
}

char	**expand_word(t_shell *shell, const char *word)
{
	t_builder	builder;
	char		quote;
	size_t		i;

	builder_init(&builder);
	quote = 0;
	i = 0;
	while (word[i])
	{
		if (!quote && (word[i] == '\'' || word[i] == '"'))
		{
			quote = word[i];
			builder.present = 1;
		}
		else if (quote == word[i])
			quote = 0;
		else if (word[i] == '$' && quote != '\'')
			i += expand_dollar(shell, &builder, word + i, quote == '"') - 1;
		else
			builder_char(&builder, word[i]);
		i++;
	}
	return (builder_done(&builder));
}

char	*expand_heredoc(t_shell *shell, const char *line)
{
	t_builder	builder;
	size_t		i;

	builder_init(&builder);
	i = 0;
	while (line[i])
	{
		if (line[i] == '$')
			i += expand_dollar(shell, &builder, line + i, 1);
		else
		{
			builder_char(&builder, line[i]);
			i++;
		}
	}
	return (buffer_take(&builder.buffer));
}
