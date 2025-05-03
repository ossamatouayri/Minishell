/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/03 14:27:29 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_printed(t_envp *node, t_envp *memory)
{
	while (*memory)
	{

	}
}

t_envp	*smallest_env(t_envp *list)
{
	t_envp	*smallest;

	if (!env)
		return (NULL);
	smallest = env;
	while (env)
	{
		if (smallest->value > env->value)
		{
			smallest = env;
		}
		env = env->next;
	}
	return (smallest);
}

void	print_export(void)
{
	t_envp	*printed;

	
}

void	b_export(char **args)
{
	if (args[0] == NULL)
	{
		print_export();
	}
	else
	{

	}
}
