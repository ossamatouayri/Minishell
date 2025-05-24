/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_unset.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/23 13:46:40 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_envp	*get_env_node(char *key);

void	delete_env_node(char *key)
{
	t_envp	*temp;
	t_envp	*node;

	temp = g_ob.envlst;
	node = get_env_node(key);
	if (node == NULL)
		return ;
	while (temp != node && temp->next != node)
		temp = temp->next;
	if (temp == NULL)
		return ;
	if (temp == node)
	{
		g_ob.envlst = temp->next;
		ft_lstdelone_env(node);
	}
	else if (temp->next == node)
	{
		temp->next = node->next;
		ft_lstdelone_env(node);
	}
}

void	b_unset(char **args)
{
	while (*args)
	{
		delete_env_node(*args);
		args++;
	}
	g_ob.exit_statu = 0;
}
