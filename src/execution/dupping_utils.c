/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dupping_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 23:19:52 by blessed           #+#    #+#             */
/*   Updated: 2025/06/04 11:34:49 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	appender(t_cmdl *cmdl, int is_exit)
{
	int	fd;

	fd = open (cmdl->next->content[0], \
		O_WRONLY | O_APPEND | O_CREAT, 0644);
	if (fd == -1)
	{
		ft_error("Error: Can't open file or creat it", 1, is_exit);
		return (-1);
	}
	dup2(fd, 1);
	close (fd);
	return (0);
}

int	truncater(t_cmdl *cmdl, int is_exit)
{
	int	fd;

	fd = open(cmdl->next->content[0], \
		O_TRUNC | O_WRONLY | O_CREAT, 0644);
	if (fd == -1)
	{
		ft_error("Error: Can't open file or creat it", 1, is_exit);
		return (-1);
	}
	dup2(fd, 1);
	close (fd);
	return (0);
}

void	piping(t_tree *tree, t_pid **pids)
{
	int		vfd[2];
	int		out;
	int		in;

	if (pipe(vfd) == -1)
	{
		ft_putendl_fd("Error: piping faild", 2);
		g_ob.exit_statu = 1;
		return ;
	}
	out = dup(1);
	in = dup(0);
	tree->left->cmdl->pipe.option = 1;
	(dup2(vfd[1], 1), close(vfd[1]), execute(tree->left, pids));
	(dup2(out, 1), close (out), dup2(vfd[0], 0), close(vfd[0]));
	tree->right->cmdl->pipe.option = 0;
	(execute(tree->right, pids), dup2(in, 0), close (in));
}

int	redirect(t_tree *tree)
{
	int	out;
	int	in;

	out = dup(1);
	in = dup(0);
	redirections(tree->cmdl, 0);
	(dup2(out, 1), close (out), dup2(in, 0), close (in));
	return (g_ob.exit_statu);
}

int	handle_builtins(t_tree *tree, t_pid **pids)
{
	int	pid;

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
	return (g_ob.exit_statu);
}
