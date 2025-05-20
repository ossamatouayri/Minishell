/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/05/17 12:08:55 by blessed          ###   ########.fr       */
=======
/*   Updated: 2025/05/19 23:19:59 by blessed          ###   ########.fr       */
>>>>>>> nameless
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	redirections(t_cmdl *cmdl, int is_exit)
{
	int	fd;

	while (cmdl)
	{
		if (cmdl->type == e_redirect && cmdl->token_type == e_in)
		{
			fd = open (cmdl->next->content[0], O_RDONLY);
			if (fd == -1)
			{
				ft_error("Error: file not found", 1, is_exit);
				return ;
			}
			dup2(fd, 0); // dup may fail search why?
			close (fd);
		}
		else if (cmdl->type == e_redirect && cmdl->token_type == e_out)
		{
			fd = open (cmdl->next->content[0], O_TRUNC | O_WRONLY | O_CREAT, 0644);
			if (fd == -1)
			{
				ft_error("Error: Can't open file or creat it", 1, is_exit);
				return ;
			}
			dup2(fd, 1);
			close (fd);
		}
		else if (cmdl->type == e_redirect && cmdl->token_type == e_appand)
		{
			fd = open (cmdl->next->content[0], O_WRONLY | O_APPEND | O_CREAT, 0644);
			if (fd == -1)
			{
				ft_error("Error: Can't open file or creat it", 1, is_exit);
				return ;
			}
			dup2(fd, 1);
			close (fd);
		}
		else if (cmdl->type == e_redirect && cmdl->token_type == e_heredoc)
			(dup2(cmdl->fd, 0), close (cmdl->fd));
		cmdl = cmdl->next;
	}
}

int	execute_builtin(t_cmdl *cmdl, int is_exit)
{
	int	out;
	int	in;

	out = dup(1);
	in = dup(0);
	redirections(cmdl, is_exit);
	if (cmdl->builtin_type == e_echo)
		b_echo(cmdl->content + 1);
	else if (cmdl->builtin_type == e_pwd)
		b_pwd(cmdl->content + 1);
	else if (cmdl->builtin_type == e_env)
		b_env(cmdl->content + 1);
	else if (cmdl->builtin_type == e_cd)
		b_cd(cmdl->content + 1);
	else if (cmdl->builtin_type == e_unset)
		b_unset(cmdl->content + 1);
	else if (cmdl->builtin_type == e_exit)
		b_exit(cmdl->content + 1);
	else if (cmdl->builtin_type == e_export)
		b_export(cmdl->content + 1);
	dup2(out, 1);
	close (out);
	dup2(in, 0);
	close (in);
	return (gob.exit_statu);
}

void	run_cmd(t_cmdl *cmdl, char **cmd_args, t_pid **pids)
{
	int		pid;
	char	*cmd;
	char	**env;

	pid = fork();
	if (pid == 0)
	{
		redirections(cmdl, 1);
		// if (cmdl->pipe.option == 1)
		// 	close (cmdl->pipe.fd_read);
		// else if (cmdl->pipe.option == 0)
		// 	close (cmdl->pipe.fd_write);
		cmd = validate_cmd(cmd_args[0]);
		env = creat_2d_env(gob.envlst);
		if (execve(cmd, cmd_args, env) == -1)
		{
			ft_error("Error: can't run command", 126, 1);
		}
	}
	ft_lstadd_back_pid(pids, ft_lstnew_pid(pid));
}

int	execute(t_ex_tree *tree, t_pid **pids)
{
	int		vfd[2];
	int		out;
	int		in;
	int		pid;

	if (tree->cmdl->type == e_redirect)
		sorter(&(tree->cmdl));
	if (tree->cmdl->type == e_and)
	{
		(execute(tree->left, pids), ft_lstwait_pid(*pids, &gob.exit_statu));
		gob.exit_statu = WEXITSTATUS (gob.exit_statu);
		if (gob.exit_statu == 0)
			execute(tree->right, pids);
	}
	else if (tree->cmdl->type == e_or)
	{
		(execute(tree->left, pids), ft_lstwait_pid(*pids, &gob.exit_statu));
		gob.exit_statu = WEXITSTATUS (gob.exit_statu);
		if (gob.exit_statu != 0)
			execute(tree->right, pids);
	}
	else if (tree->cmdl->type == e_pipe)
	{
		pipe(vfd);
		out = dup(1);
		in = dup(0);
		tree->left->cmdl->pipe.option = 1;
		(dup2(vfd[1], 1), close(vfd[1]), execute(tree->left, pids));
		(dup2(out, 1), close (out), dup2(vfd[0], 0), close(vfd[0]));
		tree->right->cmdl->pipe.option = 0;
		(execute(tree->right, pids), dup2(in, 0), close (in));
	}
	else if (tree->cmdl->type == e_builtin)
	{
		if (tree->cmdl->pipe.option != -1)
		{
			pid = fork();
			if (pid == 0)
			{
				ft_lstadd_back_pid(pids, ft_lstnew_pid(pid));
				exit (execute_builtin(tree->cmdl, 1));
			}
		}
		else
			return (execute_builtin(tree->cmdl, 0));
	}
	else if (tree->cmdl->type == e_cmd)
		run_cmd(tree->cmdl, tree->cmdl->content, pids);
	else if (tree->cmdl->type == e_redirect)
	{
		out = dup(1);
		in = dup(0);
		redirections(tree->cmdl, 0);
		(dup2(out, 1), close (out), dup2(in, 0), close (in));
	}
	return (gob.exit_statu);
}
