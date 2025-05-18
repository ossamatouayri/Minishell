/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcard.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 17:16:36 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/18 17:16:36 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	expand_wildcard(t_cmdl **cmds)
{
	t_cmdl *node;
	int i;

	node = *cms;
	i = 0;
	while (node)
	{
		while (node->content[i])
		{
			if (ft_strchr(node->content[i], '*'))
		}
	}
}
