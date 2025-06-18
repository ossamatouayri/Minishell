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

char	*expand_variable(char *str, t_envp *envlst)
{
	int		i;
	char	*expanded;
	char	*key;
	t_envp	*node;

	node = envlst;
	i = count_key(str + 1);
	if (ft_isdigit(str[1]))
		return (NULL);
	if (str[i] && str[i] == '?')
	{
		expanded = ft_itoa(exit_statu);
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

static char	*complet_change_value(int len, char *str, char *new, t_envp *envlst)
{
	char	*join;
	int		l;
	int		i;

	l = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == '$'
			&& !inside_single_quote(str, i) && str[i + 1] != '$')
		{
			join = expand_variable(str + i, envlst);
			l += ft_strlen(join);
			if (!count_key(str + i + 1))
				new[l++] = str[i];
			else
				ft_strlcat(new, join, len + 1);
			i = i + count_key(str + i + 1) + 1;
		}
		else
			new[l++] = str[i++];
	}
	return (new);
}

static char	*change_value_expand(char *str, t_envp *envlst)
{
	char	*new;
	int		len;

	len = count_len_atfer_expand(str);
	new = ft_malloc(len + 1, 0);
	if (!new)
		return (NULL);
	new = complet_change_value(len, str, new, envlst);
	return (new);
}

static char	**expand_values(char **str, t_envp *envlst)
{
	char	**new;
	int		size;
	int		i;
	int		l;

	size = count_array_length(str);
	new = ft_malloc((size + 1) * sizeof(char *), 0);
	if (!new)
		return (NULL);
	i = 0;
	l = 0;
	while (str[i])
	{
		if (check_dollar_in(str[i]))
			new[l] = change_value_expand(str[i], envlst);
		else
			new[l] = str[i];
		if (ft_strlen(new[l]))
			l++;
		i++;
	}
	new[l] = NULL;
	return (new);
}

void	expand_commands(t_cmdl **cmds, t_envp *envlst)
{
	t_cmdl	*node;

	node = *cmds;
	while (node)
	{
		if (!ft_strcmp(node->content[0], "<<"))
			node = node->next;
		else if (search_for_dollar(node->content))
		{
			node->content = expand_values(node->content, envlst);
			if (!check_quotes(node->content))
				node->content = check_for_spliting(node->content);
		}
		node = node->next;
	}
}
