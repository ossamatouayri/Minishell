/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_env.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/06/07 15:07:31 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	print_env(int *stat)
{
	t_envp	*temp;

	temp = *(ft_lstadd_back_env(NULL, 0));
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
		exit_statu = 1;
		ft_putendl_fd("Error: env: too many arguments", 2);
		return ;
	}
	else if (ft_lstadd_back_env(NULL, 0) == NULL)
	{
		exit_statu = 1;
		ft_putendl_fd("Error: env: env not found", 2);
		return ;
	}
	else
	{
		print_env(&stat);
		exit_statu = 0;
	}
	if (stat == -1)
	{
		ft_putendl_fd("env: write error: couldn't write", 2);
		exit_statu = 1;
	}
}
