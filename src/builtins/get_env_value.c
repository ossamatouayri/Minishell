/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env_value.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/06/07 15:35:02 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_env_value(char *key)
{
	t_envp	*temp;

	temp = *(ft_lstadd_back_env(NULL, 0));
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

	temp = *(ft_lstadd_back_env(NULL, 0));
	while (temp)
	{
		if (!ft_strncmp(temp->key, key, ft_strlen(key) + 1))
			return (temp);
		temp = temp->next;
	}
	return (NULL);
}
