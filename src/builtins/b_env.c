/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_env.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/06/04 10:54:36 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	print_env(int *stat)
{
	t_envp	*temp;

	temp = g_ob.envlst;
	while (temp)
	{
		if (temp->value != NULL)
			*stat = printf ("%s=%s\n", temp->key, temp->value);
		temp = temp->next;
	}
}

void	b_env(char **args)
{
	int	stat;

	stat = 0;
	if (args[0] != NULL)
	{
		g_ob.exit_statu = 1;
		ft_putendl_fd("Error: env: too many arguments", 2);
		return ;
	}
	else if (g_ob.envlst == NULL)
	{
		g_ob.exit_statu = 1;
		ft_putendl_fd("Error: env: env not found", 2);
		return ;
	}
	else
	{
		print_env(&stat);
		g_ob.exit_statu = 0;
	}
	if (stat == -1)
	{
		ft_putendl_fd("env: write error: couldn't write", 2);
		g_ob.exit_statu = 1;
	}
}
