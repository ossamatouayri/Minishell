/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_unset.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/04/25 14:45:59 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_envp	*get_env_node(char *key);

void	delete_env_node(char *key)
{
	t_envp	*temp;
	t_envp	*node;

	temp = global_ob.list_envs;
	node = get_env_node(key);
	while (temp != node && temp->next != node)
		temp = temp->next;
	if (temp == NULL);
		return ;
	if (temp == node)
	{
		global_ob.list_envs = temp->next;
		// delete the node
	}
	else if (temp->next == node)
	{
		temp->next == node->next;
		// delete node
	}
}

void	b_unset(char **args)
{
	while (*args)
	{
		delete_env_node(*args);
		args++;
	}
}
