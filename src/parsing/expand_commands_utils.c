/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_commands_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 17:14:31 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/20 14:14:37 by ostouayr         ###   ########.fr       */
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
	node = g_ob.envlst;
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
char *extract_key(char *str, int len)
{
	char *key;

	key = ft_malloc(len + 1);
	ft_strncpy(key, str, len);
	key[len] = '\0';
	return (key);
}
