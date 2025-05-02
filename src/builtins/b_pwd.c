/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_pwd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/05/02 10:01:37 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	b_pwd(char **args)
{
	char	*wd;

	if (args[0] != NULL)
	{
		ft_putendl_fd("Error: pwd: too many arguments", 2);
		global_ob.exit_statu = 1;
		return ;
	}
	wd = getcwd(NULL, 0);
	if (path == NULL)
	{
		ft_putendl_fd("Error: pwd: HOME is unsat", 2);
		global_ob.exit_statu = 1;
	}
	else
	{
		ft_putendl_fd(wd, STDOUT_FILENO);
		global_ob.exit_statu = 0;
	}
	free(wd);
}
