/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_env.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/06/07 16:51:14 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	print_env(int *stat)
{
	t_envp	*temp;

	temp = *(ft_env(NULL, 0));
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
		g_exit_statu = 1;
		ft_putendl_fd("Error: env: too many arguments", 2);
		return ;
	}
	else if (ft_env(NULL, 0) == NULL)
	{
		g_exit_statu = 1;
		ft_putendl_fd("Error: env: env not found", 2);
		return ;
	}
	else
	{
		print_env(&stat);
		g_exit_statu = 0;
	}
	if (stat == -1)
	{
		ft_putendl_fd("env: write error: couldn't write", 2);
		g_exit_statu = 1;
	}
}
