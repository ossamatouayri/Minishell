/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:50:06 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/11 13:50:06 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_quotes(char **content)
{
	int	i;
	int	j;

	i = 0;
	if (!content)
		return (0);
	while (content[i])
	{
		j = 0;
		while (content[i][j])
		{
			if (content[i][j] == '\'' || content[i][j] == '\"')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

void	complet_remove__quotes(char *content, int *i, char quote, char *new)
{
	while (*content)
	{
		quote = '\0';
		if (*content == '\'' || *content == '\"')
		{
			quote = *content;
			content++;
		}
		while (*content && *content != quote)
		{
			if ((*content == '\'' || *content == '\"')
				&& (quote == '\0'))
				break ;
			new[*i] = *content;
			*i = *i + 1;
			content++;
		}
		if (*content && quote != '\0')
			content++;
	}
}

char	*remove_and_copy(char *content)
{
	int		i;
	char	quote;
	char	*new;
	int		size;

	i = 0;
	quote = '\0';
	size = count_new_size(content);
	new = ft_malloc(size + 1, 0);
	if (!new)
		return (NULL);
	complet_remove__quotes(content, &i, quote, new);
	new[i] = '\0';
	return (new);
}

char	**apply_remove_quotes(char **content)
{
	int		i;
	char	**new;
	int		size;

	size = count_array_length(content);
	new = ft_malloc((size + 1) * sizeof(char *), 0);
	if (!new)
		return (NULL);
	i = 0;
	while (i < size)
	{
		new[i] = remove_and_copy(content[i]);
		i++;
	}
	new[i] = NULL;
	return (new);
}

void	remove_quotes(t_cmdl **cmds)
{
	t_cmdl	*node;

	node = *cmds;
	while (node)
	{
		if (check_quotes(node->content))
			node->content = apply_remove_quotes(node->content);
		node = node->next;
	}
}
