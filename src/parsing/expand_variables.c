/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_variables.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:28:24 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/10 12:22:16 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void expand_values(char **content)
{
	int i;
	int len;
	char *join;

	i = 1;
	while (content[i])
	{
		len = len_to_dollar(content[i]);
		join = malloc(len);
		ft_strncpy(join, content[i], len);
		i++;
	}
}
