/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complete_expand_commands.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 17:15:45 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/18 21:49:56 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_key(char *str)
{
	int	i;

	i = 0;
	if (str[i] && (str[i] == '?' || ft_isdigit(str[i])))
		return (1);
	while (str[i] && str[i] != '$' && ft_isalnum(str[i]))
		i++;
	return (i);
}

int	count_variable_len(char *str)
{
	int		len;
	char	*key;
	t_envp	*node;
	int		total;

	if (str[1] == '?')
		return (ft_number_len(g_exit_statu));
	len = count_key(str + 1);
	key = extract_key(str + 1, len);
	node = *ft_env(NULL, 0);
	total = 1;
	while (node)
	{
		if (!ft_strcmp(key, node->key))
		{
			total = ft_strlen(node->value);
			break ;
		}
		node = node->next;
	}
	return (total);
}

int	count_len_atfer_expand(char *str)
{
	int	i;
	int	len;
	int	variable;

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
