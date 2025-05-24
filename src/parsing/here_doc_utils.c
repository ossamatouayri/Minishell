/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:44:59 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/24 17:45:33 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_expand_inside(char *delimiter)
{
	int	i;

	i = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\'' || delimiter[i] == '\"')
			return (0);
		i++;
	}
	return (1);
}

int	count_len_atfer_expand_here_doc(char *str)
{
	int	i;
	int	len;
	int	variable;

	i = 0;
	variable = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] != '$')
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
