/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_env.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/02 14:59:11 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	print_env(void)
{
	t_envp	*temp;

	temp = global_ob.list_envs;
	while (temp)
	{
		if (temp->value != NULL)
			printf ("%s=%s\n", temp->key, temp->value);
		temp = temp->next;
	}
}

void	b_env(char **args)
{
	if (args[0] != NULL)
	{
		global_ob.exit_statu = 1;
		ft_putendl_fd("Error: env: too many arguments", 2);
		return ;
	}
	else if (global_ob.list_envs == NULL)
	{
		global_ob.exit_statu = 1;
		ft_putendl_fd("Error: env: env not found", 2);
		return ;
	}
	else
	{
		print_env();
		global_ob.exit_statu = 0;
	}
}
