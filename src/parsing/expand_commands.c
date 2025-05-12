/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_commands.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 13:55:52 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/11 13:55:52 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int search_for_dollar(char **content)
{
	int i;
	int j;

	i = 0;
	while (content[i])
	{
		j = 0;
		while (content[i][j])
		{
			if (content[i][j] == '$')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
int should_expand(char **content)
{
	int i;
	int j;
	char quote;

	i = 0;
	while (content[i])
	{
		j = 0;
		while (content[i][j])
		{
			if (content[i][j] == '\'' || content[i][j] == '\"')
			{
				quote = content[i][j];
				j++;
			}
			while (content[i][i] && content[i][j] != quote)
			{
				if (content[i][j] == '$' && quote == '\'')
					return (0);
				j++;
			}
			j++;
		}
		i++;
	}
	return (1);
}
int check_dollar_in(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$')
			return (1);
		i++;
	}
	return (0);
}

char *search_for_value(char *str)
{
	t_envp *node;
	char *new;

	if (!str)
		return (NULL);
	node = gob.envlst;
	new = NULL;
	while (node)
	{
		if (!ft_strcmp(str, node->key))
		{
			new = ft_strdup(node->value);
			return (new);
		}
		node = node->next;
	}
	return (new);
}

int count_len_after_expand(char *str)
{
	int i;
	int total;
	int new_len;
	char quote;
	int len;
	t_envp *node;

	node = gob.envlst;
	i = 0;
	total = 0;
	new_len = 0;
	while (str[i])
	{
		if (str[i] == '\'' || str[i] == '\"')
		{
			quote = str[i];
			i++;
		}
		if (str[i] == '$' && quote != '\'')
		{
			while (str[i] && str[i] == '$')
				i++;
			len = len_to_dollar(str + i);
			while (node)
			{
				if (!ft_strncmp(str + i, node->key, len))
				{
					total += ft_strlen(node->value);
					i += len;
				}
				node = node->next;
			}
		}
		while (str[i] && str[i] != quote)
			i++;
		i++;
	}
	return (total + new_len);
}

char *change_value_expand(char *str)
{
	// char *save;
	// char *new;
	int new_len;
	// int i;

	// i = 0;
	new_len = count_len_after_expand(str);
	printf("%d\n", new_len);
	return (str);
}
char **expand_values(char **str)
{
	char **new;
	int size;
	int i;

	size = count_array_length(str);
	new = ft_malloc((size + 1) * sizeof(char *));
	if (!new)
		return (NULL);
	i = 0;
	while (str[i])
	{
		if (check_dollar_in(str[i]))
			new[i] = change_value_expand(str[i]);
		else
			new[i] = str[i];
		i++;
	}
	new[i] = NULL;
	return(new);
}

void expand_commands(t_cmdl **cmds)
{
	t_cmdl *node;

	node = *cmds;
	while (node)
	{
		if (search_for_dollar(node->content))
		{
			node->content = expand_values(node->content);
		}
		node = node->next;
	}
}
