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
char *extract_key(char *str, int len)
{
	char *key;

	key = ft_malloc(len + 1);
	ft_strncpy(key, str, len);
	key[len] = '\0';
	return (key);
}

int count_variable_len(char *str)
{
	int i;
	int len;
	char *key;
	t_envp *node;

	i = 1;
	len = 0;
	node = gob.envlst;
	while (str[i] && str[i] != '$' && !ft_isalnum(str[i]))
	{
		len++;
		i++;
	}
	key = extract_key(str, len);
	while (node)
	{
		if (!ft_strcmp(key, node->key))
		{
			len += ft_strlen(node->value);
		}
		node = node->next;
	}
	return (i);
}

int count_len_atfer_expand(char *str)
{
	int i;
	int len;

	i = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '$' && !inside_single_quote(str, i))
		{
			len += count_variable_len(str + i);
		}
		len++;
		i++;
	}
	return (0);
}


int inside_single_quote(char *str, int i)
{
	int j;
	char quote;

	j = 0;
	while (str[j])
	{
		if (str[j] == '\'' || str[j] == '\"')
		{
			quote = str[j];
			j++;
		}
		while (str[j] && str[j] != quote)
		{
			if (str[j] == '$' && j == i && quote == '\'')
				return (1);
			j++;
		}
		j++;
	}
	return (0);
}
char *change_value_expand(char *str)
{
	int i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && inside_single_quote(str, i))
		{
			printf("yes\n");
		}
		i++;
	}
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
