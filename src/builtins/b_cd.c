/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/04/18 13:53:42 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_env_value(char *key);

void	swap_env_wd()
{
	char	*temp;

	
}

void	b_cd(char **args)
{
	char	*cwd;
	char	*path;

	cwd = getcwd(NULL, 0);
	if (args[1] != NULL)
	{
		ft_putendl_fd("Error: cd: too many arguments", 2);
		global_ob.exit_statu = 1;
		return ;
	}
	if (args[0] == NULL)
	{
		path = get_env_value("HOME");
		if (path == NULL)
		{
			ft_putendl_fd("Error: cd: HOME is unsat", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		if (chdir(path) == 0)
		{
			ft_putendl_fd("Error: cd: HOME path not found", 2);
			global_ob.exit_statu = 1;
			return ;
		}
	}
	else if (ft_strncmp(args[0], "-") == 0)
	{
		path = get_env_value("OLDPWD");
		if (path == NULL)
		{
			ft_putendl_fd("Error: cd: OLDPWD is unsat", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		if (chdir(path) == 0)
		{
			ft_putendl_fd("Error: cd: old path not found", 2);
			global_ob.exit_statu = 1;
			return ;
		}
	}
	else
	{
		if (chdir(args[0]) == 0)
		{
			ft_putendl_fd("Error: cd: path not found", 2);
			global_ob.exit_statu = 1;
			return ;
		}
	}
}
