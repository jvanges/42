/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builder.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jvan-ges <jvan-ges@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 00:21:00 by jvan-ges          #+#    #+#             */
/*   Updated: 2026/12/17 00:21:00 by jvan-ges         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	builder_init(t_builder *builder)
{
	buffer_init(&builder->buffer);
	builder->fields = NULL;
	builder->present = 0;
}

void	builder_char(t_builder *builder, char c)
{
	buffer_char(&builder->buffer, c);
	builder->present = 1;
}

void	builder_field(t_builder *builder)
{
	t_list	*node;
	char	*field;

	if (!builder->present)
		return ;
	field = buffer_take(&builder->buffer);
	node = ft_lstnew(field);
	if (!node)
	{
		free(field);
		error_message("malloc", "memory allocation failed");
		exit(2);
	}
	ft_lstadd_back(&builder->fields, node);
	builder->present = 0;
}

void	builder_string(t_builder *builder, const char *str, int split)
{
	while (str && *str)
	{
		if (split && is_space(*str))
			builder_field(builder);
		else
			builder_char(builder, *str);
		str++;
	}
}

char	**builder_done(t_builder *builder)
{
	builder_field(builder);
	return (list_to_array(builder->fields));
}
