/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_pwd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/05/10 09:44:23 by aabouriz         ###   ########.fr       */
=======
/*   Updated: 2025/05/19 23:20:51 by blessed          ###   ########.fr       */
>>>>>>> nameless
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	b_pwd(char **args)
{
	char	*wd;

	if (args[0] != NULL)
	{
		ft_putendl_fd("Error: pwd: too many arguments", 2);
		gob.exit_statu = 1;
		return ;
	}
	wd = getcwd(NULL, 0);
	if (wd == NULL)
	{
		ft_putendl_fd("Error: pwd: wd not found", 2);
		gob.exit_statu = 1;
	}
	else
	{
		ft_putendl_fd(wd, STDOUT_FILENO);
		gob.exit_statu = 0;
	}
	free(wd);
}
