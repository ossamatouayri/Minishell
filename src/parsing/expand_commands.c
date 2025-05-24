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

int	inside_single_quote(char *str, int i)
{
	int		j;
	char	quote;

	j = 0;
	while (str[j] != '\0')
	{
		if (str[j] == '\'' || str[j] == '\"')
			quote = str[j++];
		while (str[j] && str[j] != quote)
		{
			if (quote != '\'' && quote != '\"'
				&& (str[j] == '\'' || str[j] == '\"'))
				break ;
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

char	*expand_variable(char *str)
{
	int		i;
	char	*expanded;
	char	*key;
	t_envp	*node;

	node = g_ob.envlst;
	i = count_key(str + 1);
	if (str[i] && str[i] == '?')
	{
		expanded = ft_itoa(g_ob.exit_statu);
		return (expanded);
	}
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

char	*complet_change_value(int len, char *str, int *i, char *new)
{
	char	*join;
	int		l;

	l = 0;
	while (str[*i])
	{
		if (str[*i] == '$'&& !inside_single_quote(str, *i) && str[*i + 1] != '$')
		{
			join = expand_variable(str + *i);
			l += ft_strlen(join);
			if (!count_key(str + *i + 1))
				new[l++] = str[*i];
			else
				ft_strlcat(new, join, len + 1);
			*i = *i + count_key(str + *i + 1) + 1;
		}
		else
		{
			new[l] = str[*i];
			l++;
			*i = *i + 1;
		}
	}
	return (new);
}

char	*change_value_expand(char *str)
{
	int		i;
	char	*new;
	int		len;

	i = 0;
	len = count_len_atfer_expand(str);
	new = ft_malloc(len + 1);
	if (!new)
		return (NULL);
	new = complet_change_value(len, str, &i, new);
	return (new);
}

char	**expand_values(char **str)
{
	char	**new;
	int		size;
	int		i;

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

void	expand_commands(t_cmdl **cmds)
{
	t_cmdl	*node;

	node = *cmds;
	while (node)
	{
		if (!ft_strcmp(node->content[0], "<<"))
			node = node->next;
		else if (search_for_dollar(node->content))
			node->content = expand_values(node->content);
		node = node->next;
	}
}
