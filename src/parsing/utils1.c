/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 18:05:46 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/10 18:39:15 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int is_operator_for_options(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strncmp(cmd, "&&", 3) || !ft_strncmp(cmd, "||", 3))
		return (1);
	return (0);
}

int check_redirections(char *content)
{
	if (!content)
		return (0);
	if (!ft_strncmp(content, ">", 2) || !ft_strncmp(content, ">>", 3) ||
		!ft_strncmp(content, "<", 2) || !ft_strncmp(content, "<<", 3))
		return (1);
	return (0);
}

char	**advanced_split(char *str, char *charset)
{
	int		i;
	char	**result;
	int		len;
	int		j;

	i = 0;
	j = 0;
	(void)i;
	(void)j;
	len = count_words(str, charset);
	if (len ==  -1)
		return (ft_putstr_fd("syntax error near unexpected token \n", 1), NULL);
	result = (char **)ft_malloc(sizeof(char *) * (len + 1));
	if (!result)
		return (0);
	complete_split(result, str, charset);
	return (result);
}
int check_quotes(char **content)
{
	int i;
	int j;

	i = 0;
	while (content[i])
	{
		j = 0;
		while (content[i][j])
		{
			if (content[i][j] == '\''|| content[i][j] == '\"')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int count_new_size(char *str)
{
	int i;
	char quote;

	i = 0;
	while (*str)
	{
		if (*str == '\'' || *str == '\"')
		{
			quote = *str;
			str++;
		}
		while (*str && *str != quote)
		{
			str++;
			i++;
		}
		str++;
	}
	return (i);
}
char *remove_and_copy(char *content)
{
	int i;
	char quote;
	char *new;
	int size;

	i = 0;
	size = count_new_size(content);
	new = ft_malloc(size + 1);
	if (!new)
		return(NULL);
	while (*content)
	{
		if (*content == '\'' || *content == '\"')
		{
			quote = *content;
			content++;
		}
		while (*content && *content != quote)
		{
			new[i] = *content;
			i++;
			content++;
		}
		content++;
	}
	new[i] = '\0';
	return (new);
}

char **apply_remove_quotes(char **content)
{
	int i;
	char **new;
	int size;

	size = count_array_length(content);
	new = ft_malloc((size + 1)* sizeof(char *));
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

void remove_quotes(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	while (node)
	{
		if (check_quotes(node->content))
			node->content = apply_remove_quotes(node->content);
		node = node->next;
	}
}
