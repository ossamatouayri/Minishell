/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/10 17:49:31 by aabouriz         ###   ########.fr       */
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
	oldpwd = ft_strdupm(save);
	if (node == NULL)
		ft_lstadd_back_env(&gob.envlst, ft_lstnew_env(ft_strdupm("OLDPWD"), oldpwd));
	else
	{
		if (node->value)
			free (node->value);
		node->value = oldpwd;
	}
	node = get_env_node("PWD");
	pwd = ft_strdupm(cwd);
	if (node == NULL)
		ft_lstadd_back_env(&gob.envlst, ft_lstnew_env(ft_strdupm("PWD"), pwd));
	else
	{
		if (node->value)
			free (node->value);
		node->value = pwd;
	}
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
		gob.exit_statu = 1;
		free (cwd);
		return ;
	}
	else if (args[0] == NULL)
	{
		path = get_env_value("HOME");
		if (path == NULL)
		{
			ft_putendl_fd("Error: cd: HOME is unsat", 2);
			gob.exit_statu = 1;
			return ;
		}
		if (chdir(path) < 0)
		{
			ft_putendl_fd("Error: cd: HOME path not found", 2);
			gob.exit_statu = 1;
			free (cwd);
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
			gob.exit_statu = 1;
			free (cwd);
			return ;
		}
		if (chdir(path) < 0)
		{
			ft_putendl_fd("Error: cd: old path not found", 2);
			gob.exit_statu = 1;
			free (cwd);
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
			gob.exit_statu = 1;
			free (cwd);
			return ;
		}
		swap_env_wd(cwd);
	}
	gob.exit_statu = 0;
	free (cwd);
}
