/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/09 18:12:49 by aabouriz         ###   ########.fr       */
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

void	run_cmd(char **cmd_args, t_pid **pids)
{
	int		pid;
	char	*cmd;
	char	**env;

	pid = fork();
	if (pid == 0)
	{
		cmd = validate_cmd(cmd_args[0]);
		env = creat_2d_env(global_ob.list_envs);
		if (execve(cmd, cmd_args, env) == -1)
		{
			// free(cmd);
			ft_error("Error: can't run command", 126);
		}
	}
	ft_lstadd_back_pid(pids, ft_lstnew_pid(pid));
}

int	execute(t_ex_tree *tree)
{
	t_pid	*pids;
	int		vfd[2];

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
		pipe(vfd);
		dup2(vfd[1], 1);
		execute(tree->left);
		dup2(vfd[0], 0);
		return (execute(tree->right));
	}
	else if (tree->cmdl->type == e_builtin)
	{
		return (execute_builtin(tree->cmdl));
	}
	else if (tree->cmdl->type == e_cmd)
	{
		pids = NULL;
		run_cmd(tree->cmdl->content, &pids);
		ft_lstwait_pid(pids, &global_ob.exit_statu);
		global_ob.exit_statu = WEXITSTATUS (global_ob.exit_statu);
		return (global_ob.exit_statu);
	}
	return (1);
}
