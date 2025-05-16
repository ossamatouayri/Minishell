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
int count_key(char *str)
{
	int i;

	i = 0;
	while (str[i] && str[i] != '$' && ft_isalnum(str[i]))
		i++;
	return (i);
}
int count_variable_len(char *str)
{
	int len;
	char *key;
	t_envp *node;
	int total;

	len = count_key(str + 1);
	key = extract_key(str + 1, len);
	node = gob.envlst;
	total = 1;
	while (node)
	{
		if (!ft_strcmp(key, node->key))
		{
			total = ft_strlen(node->value);
			break;
		}
		node = node->next;
	}
	return (total);
}

int count_len_atfer_expand(char *str)
{
	int i;
	int len;
	int variable;

	i = 0;
	variable = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '$' && !inside_single_quote(str, i) && str[i + 1] != '$')
		{
			variable = count_variable_len(str + i);
			len += variable;
			i += count_key(str + i + 1) + 1;
		}
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

int inside_single_quote(char *str, int i)
{
	int j;
	char quote;

	j = 0;
	while (str[j] != '\0')
	{
		if (str[j] == '\'' || str[j] == '\"')
		{
			quote = str[j];
			j++;
		}
		while (str[j] && str[j] != quote)
		{
			if(quote != '\'' && quote != '\"' && (str[j] == '\'' || str[j] == '\"'))
				break;
			if (str[j] == '$' && j == i && quote == '\'')
				return (1);
			j++;
		}
		if (str[j] && str[j] == quote)
		{
			quote = '\0';
			j++;
		}
	}
	return (0);
}

char *expand_variable(char *str)
{
	int i;
	// int len;
	char *expanded;
	char *key;
	t_envp *node;

	node = gob.envlst;
	// len = count_variable_len(str);
	i = count_key(str + 1);
	key = extract_key(str + 1, i);
	while (node)
	{
		if (!ft_strcmp(key, node->key))
		{
			expanded = ft_strdup(node->value);
			return (expanded);
		}
		node = node->next;
	}
	return (NULL);
}
char *change_value_expand(char *str)
{
	int i;
	char *new;
	int len;
	int l;
	char *join;

	i = 0;
	len = count_len_atfer_expand(str);
	new = ft_malloc(len + 1);
	if (!new)
		return (NULL);
	l = 0;
	while (str[i])
	{
		if (str[i] == '$' && !inside_single_quote(str, i) && str[i + 1] != '$')
		{
			join = expand_variable(str + i);
			l += ft_strlen(join);
			if (!count_key(str + i + 1))
			{
				new[l] = str[i];
				l++;
			}else
			{
				ft_strlcat(new, join, len + 1);
			}
			i += count_key(str + i + 1) + 1;
		}
		else
		{
			new[l] = str[i];
			l++;
			i++;
		}
	}
	return (new);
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
		if (!ft_strcmp(node->content[0], "<<"))
			node = node->next;
		else if (search_for_dollar(node->content))
		{
			node->content = expand_values(node->content);
		}
		node = node->next;
	}
}
