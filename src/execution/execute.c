/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/14 09:32:34 by blessed          ###   ########.fr       */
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
		return (gob.exit_statu);
	}
	else if (cmdl->builtin_type == e_env)
	{
		b_env(cmdl->content + 1);
		return (gob.exit_statu);
	}
	else if (cmdl->builtin_type == e_cd)
	{
		b_cd(cmdl->content + 1);
		return (gob.exit_statu);
	}
	else if (cmdl->builtin_type == e_unset)
	{
		b_unset(cmdl->content + 1);
		return (0);
	}
	else if (cmdl->builtin_type == e_exit)
	{
		b_exit(cmdl->content + 1);
		return (gob.exit_statu);
	}
	else if (cmdl->builtin_type == e_export)
	{
		b_export(cmdl->content + 1);
		return (gob.exit_statu);
	}
	return (0);
}

void	redirections(t_cmdl *cmdl)
{
	int	fd;

	while (cmdl)
	{
		if (cmdl->type == e_redirect && cmdl->token_type == e_in)
		{
			fd = open (cmdl->next->content[0], O_RDONLY);
			if (fd == -1)
				ft_error("Error: file not found", 1);
			dup2(fd, 0); // it fail search why?
			close (fd);
		}
		else if (cmdl->type == e_redirect && cmdl->token_type == e_out)
		{
			fd = open (cmdl->next->content[0], O_TRUNC | O_WRONLY | O_CREAT, 0644);
			if (fd == -1)
				ft_error("Error: Can't open file or creat it", 1);
			dup2(fd, 1);
			close (fd);
		}
		else if (cmdl->type == e_redirect && cmdl->token_type == e_appand)
		{
			fd = open (cmdl->next->content[0], O_WRONLY | O_APPEND | O_CREAT, 0644);
			if (fd == -1)
				ft_error("Error: Can't open file or creat it", 1);
			dup2(fd, 1);
			close (fd);
		}
		cmdl = cmdl->next;
	}
}

void	run_cmd(t_cmdl *cmdl, char **cmd_args, t_pid **pids)
{
	int		pid;
	char	*cmd;
	char	**env;

	pid = fork();
	if (pid == 0)
	{
		redirections(cmdl);
		if (cmdl->pipe.option == 1)
			close (cmdl->pipe.fd_read);
		else if (cmdl->pipe.option == 0)
			close (cmdl->pipe.fd_write);
		cmd = validate_cmd(cmd_args[0]);
		env = creat_2d_env(gob.envlst);
		if (execve(cmd, cmd_args, env) == -1)
		{
			ft_error("Error: can't run command", 126);
		}
	}
	ft_lstadd_back_pid(pids, ft_lstnew_pid(pid));
}

int	execute(t_ex_tree *tree, t_pid **pids)
{
	int		vfd[2];

	// printf ("-> %s > %d\n", tree->cmdl->content[0], tree->cmdl->pipe.option);
	// if (tree->cmdl->pipe.option == 1)
	// {
	// 	dup2(tree->cmdl->pipe.fd_write, 1);
	// 	close (tree->cmdl->pipe.fd_write);
	// }
	// else if (tree->cmdl->pipe.option == 0)
	// {
	// 	dup2(tree->cmdl->pipe.fd_read, 0);
	// 	close (tree->cmdl->pipe.fd_read);
	// }
	if (tree->cmdl->type == e_and)
	{
		execute(tree->left, pids);
		ft_lstwait_pid(*pids, &gob.exit_statu);
		gob.exit_statu = WEXITSTATUS (gob.exit_statu);
		if (gob.exit_statu == 0)
			execute(tree->right, pids);
	}
	else if (tree->cmdl->type == e_or)
	{
		execute(tree->left, pids);
		ft_lstwait_pid(*pids, &gob.exit_statu);
		gob.exit_statu = WEXITSTATUS (gob.exit_statu);
		if (gob.exit_statu != 0)
			execute(tree->right, pids);
	}
	else if (tree->cmdl->type == e_pipe)
	{
		pipe(vfd);
		tree->left->cmdl->pipe.fd_write = vfd[1];
		tree->left->cmdl->pipe.fd_read = vfd[0];
		tree->left->cmdl->pipe.option = 1;
		int out = dup(1);
		int in = dup(0);
		dup2(vfd[1], 1);
		close(vfd[1]);
		execute(tree->left, pids);
		dup2(out, 1);
		dup2(vfd[0], 0);
		close(vfd[0]);
		tree->right->cmdl->pipe.fd_write = vfd[1];
		tree->right->cmdl->pipe.fd_read = vfd[0];
		tree->right->cmdl->pipe.option = 0;
		execute(tree->right, pids);
		dup2(in, 0);
		return (gob.exit_statu);
	}
	else if (tree->cmdl->type == e_builtin)
	{
		return (execute_builtin(tree->cmdl));
	}
	else if (tree->cmdl->type == e_cmd)
	{
		run_cmd(tree->cmdl, tree->cmdl->content, pids);
		return (gob.exit_statu);
	}
	return (1);
}
