/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/08 09:28:59 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	execute_builtin(t_cmdl *cmdl)
{
	if (cmdl->builtin_type == e_echo)
	{
		b_echo(cmdl->content + 1);
		return (0);
	}
	else if (cmdl->builtin_type == e_pwd)
	{
		b_pwd(cmdl->content + 1);
		return (global_ob.exit_statu);
	}
	else if (cmdl->builtin_type == e_env)
	{
		b_env(cmdl->content + 1);
		return (global_ob.exit_statu);
	}
	else if (cmdl->builtin_type == e_cd)
	{
		b_cd(cmdl->content + 1);
		return (global_ob.exit_statu);
	}
	else if (cmdl->builtin_type == e_unset)
	{
		b_unset(cmdl->content + 1);
		return (0);
	}
	else if (cmdl->builtin_type == e_exit)
	{
		b_exit(cmdl->content + 1);
		return (global_ob.exit_statu);
	}
	else if (cmdl->builtin_type == e_export)
	{
		b_export(cmdl->content + 1);
		return (global_ob.exit_statu);
	}
	return (0);
}

int	run_cmd(char **cmd_args)
{
	int		pid;
	char	*cmd;

	pid = fork();
	cmd = validate_cmd(cmd_args[0], env);
	if (execve(cmd, cmd_args, env) == -1)
	{
		free(cmd);
		error("Error: can't run command", 126);
	}
}

int	execute(t_ex_tree *tree)
{
	if (tree->cmdl->type == e_and)
	{
		return (!(!execute(tree->left) && !execute(tree->right)));
	}
	else if (tree->cmdl->type == e_or)
	{
		return (!(!execute(tree->left) || !execute(tree->right)));
	}
	else if (tree->cmdl->type == e_pipe)
	{
		// to do
	}
	else if (tree->cmdl->type == e_builtin)
	{
		return (execute_builtin(tree->cmdl));
	}
	else if (tree->cmdl->type == e_cmd)
	{
		return (run_cmd(tree->cmdl->content));
	}
	return (1);
}
