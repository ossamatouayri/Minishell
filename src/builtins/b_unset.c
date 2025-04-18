/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_unset.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/04/18 21:21:31 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	get_env_value(char *key)
{
	t_envp	*temp;

	temp = global_ob.list_envs;
	while (temp)
	{
		if (ft_strncmp(temp->key, key, ft_strlen(key) + 1))
		{

			temp->value = NULL;
		}
		temp = temp->next;
	}
	return (NULL);
}

void	b_unset(char **args)
{
	while (*args)
	{

	}
}
