/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_cd.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 18:45:35 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	change_pwd(char *cwd)
{
	t_envp	*node;
	char	*pwd;

	node = get_env_node("PWD");
	pwd = ft_strdupm(cwd);
	if (node == NULL)
		ft_lstadd_back_env(&g_ob.envlst, ft_lstnew_env(ft_strdupm("PWD"), pwd));
	else
	{
		if (node->value)
			free (node->value);
		node->value = pwd;
	}
}

static void	swap_env_wd(char *save)
{
	t_envp	*node;
	char	*cwd;
	char	*owd;

	cwd = getcwd(NULL, 0);
	node = get_env_node("OLDPWD");
	owd = ft_strdupm(save);
	if (node == NULL)
	{
		ft_lstadd_back_env(&g_ob.envlst, \
			ft_lstnew_env(ft_strdupm("OLDPWD"), owd));
	}
	else
	{
		if (node->value)
			free (node->value);
		node->value = owd;
	}
	change_pwd(cwd);
	free (cwd);
}

static void	go_to_home(char *cwd, char **args)
{
	char	*path;

	path = get_env_value("HOME");
	if (path == NULL)
	{
		ft_error("Error: cd: HOME is unsat", 1, 0);
		free (cwd);
		return ;
	}
	if (chdir(path) < 0)
	{
		ft_error("Error: cd: HOME path not found", 1, 0);
		free (cwd);
		return ;
	}
	swap_env_wd(cwd);
	b_pwd(args);
}

static void	go_back(char *cwd, char **args)
{
	char	*path;

	path = get_env_value("OLDPWD");
	if (path == NULL)
	{
		ft_error("Error: cd: OLDPWD is unsat", 1, 0);
		free (cwd);
		return ;
	}
	if (chdir(path) < 0)
	{
		ft_error("Error: cd: old path not found", 1, 0);
		free (cwd);
		return ;
	}
	swap_env_wd(cwd);
	b_pwd(args + 1);
}

void	b_cd(char **args)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (args[0] != NULL && args[1] != NULL)
	{
		ft_error("Error: cd: too many arguments", 1, 0);
		free (cwd);
		return ;
	}
	else if (args[0] == NULL)
		go_to_home(cwd, args);
	else if (ft_strncmp(args[0], "-", 2) == 0)
		go_back(cwd, args);
	else
	{
		if (chdir(args[0]) < 0)
		{
			ft_error("Error: cd: path not found", 1, 0);
			return (free (cwd));
		}
		swap_env_wd(cwd);
	}
	g_ob.exit_statu = 0;
	free (cwd);
}
