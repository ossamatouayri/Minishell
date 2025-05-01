/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/01 21:25:07 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_env_value(char *key);
t_envp	*get_env_node(char *key);

void	swap_env_wd(char *save)
{
	t_envp	*node;
	char	*cwd;
	char	*pwd;
	char	*oldpwd;

	cwd = getcwd(NULL, 0);
	node = get_env_node("OLDPWD");
	pwd = ft_strdup(save);
	node->value = pwd;
	node = get_env_node("PWD");
	oldpwd = ft_strdup(cwd);
	node->value = oldpwd;
	free (cwd);
}

void	b_cd(char **args)
{
	char	*path;
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (args[0] != NULL && args[1] != NULL)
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
		if (chdir(path) < 0)
		{
			ft_putendl_fd("Error: cd: HOME path not found", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		swap_env_wd(cwd);
		b_pwd(args);
	}
	else if (ft_strncmp(args[0], "-", 2) == 0)
	{
		path = get_env_value("OLDPWD");
		if (path == NULL)
		{
			ft_putendl_fd("Error: cd: OLDPWD is unsat", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		if (chdir(path) < 0)
		{
			ft_putendl_fd("Error: cd: old path not found", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		swap_env_wd(cwd);
		b_pwd(args + 1);
	}
	else
	{
		if (chdir(args[0]) < 0)
		{
			ft_putendl_fd("Error: cd: path not found", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		swap_env_wd(cwd);
	}
	free (cwd);
}
