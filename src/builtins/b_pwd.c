/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_pwd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 23:20:51 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	b_pwd(char **args)
{
	char	*wd;

	if (!args)
		return ;
	if (args[0] != NULL)
	{
		ft_putendl_fd("Error: pwd: too many arguments", 2);
		g_ob.exit_statu = 1;
		return ;
	}
	wd = getcwd(NULL, 0);
	if (wd == NULL)
	{
		ft_putendl_fd("Error: pwd: wd not found", 2);
		g_ob.exit_statu = 1;
	}
	else
	{
		ft_putendl_fd(wd, STDOUT_FILENO);
		g_ob.exit_statu = 0;
	}
	free(wd);
}
