/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env_value.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/04/18 18:14:24 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_value(char *key)
{
	t_envp	*temp;

	temp = global_ob.list_envs;
	while (temp)
	{
		if (ft_strncmp(temp->key, key, ft_strlen(key) + 1))
			return (temp->value);
		temp = temp->next;
	}
	return (NULL);
}

t_envp	*get_env_node(char *key)
{
	t_envp	*temp;

	temp = global_ob.list_envs;
	while (temp)
	{
		if (ft_strncmp(temp->key, key, ft_strlen(key) + 1))
			return (temp);
		temp = temp->next;
	}
	return (NULL);
}
