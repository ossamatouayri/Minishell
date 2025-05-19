/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env_value.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 18:45:35 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_env_value(char *key)
{
	t_envp	*temp;

	temp = g_ob.envlst;
	while (temp)
	{
		if (!ft_strncmp(temp->key, key, ft_strlen(key) + 1))
			return (temp->value);
		temp = temp->next;
	}
	return (NULL);
}

t_envp	*get_env_node(char *key)
{
	t_envp	*temp;

	temp = g_ob.envlst;
	while (temp)
	{
		if (!ft_strncmp(temp->key, key, ft_strlen(key) + 1))
			return (temp);
		temp = temp->next;
	}
	return (NULL);
}
