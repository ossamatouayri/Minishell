/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dupping_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
<<<<<<< HEAD
/*   Created: 2025/05/19 18:01:32 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 22:59:15 by blessed          ###   ########.fr       */
=======
/*   Created: 2025/05/19 23:19:52 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 23:19:53 by blessed          ###   ########.fr       */
>>>>>>> nameless
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	appender(t_cmdl *cmdl, int is_exit)
{
	int	fd;

	fd = open (cmdl->next->content[0], \
		O_WRONLY | O_APPEND | O_CREAT, 0644);
	if (fd == -1)
	{
		ft_error("Error: Can't open file or creat it", 1, is_exit);
		return ;
	}
	dup2(fd, 1);
	close (fd);
}

void	truncater(t_cmdl *cmdl, int is_exit)
{
	int	fd;

	fd = open(cmdl->next->content[0], \
		O_TRUNC | O_WRONLY | O_CREAT, 0644);
	if (fd == -1)
	{
		ft_error("Error: Can't open file or creat it", 1, is_exit);
		return ;
	}
	dup2(fd, 1);
	close (fd);
}

void	piping(t_tree *tree, t_pid **pids)
{
	int		vfd[2];
	int		out;
	int		in;

	pipe(vfd);
	out = dup(1);
	in = dup(0);
	tree->left->cmdl->pipe.option = 1;
	(dup2(vfd[1], 1), close(vfd[1]), execute(tree->left, pids));
	(dup2(out, 1), close (out), dup2(vfd[0], 0), close(vfd[0]));
	tree->right->cmdl->pipe.option = 0;
	(execute(tree->right, pids), dup2(in, 0), close (in));
}

void	redirect(t_tree *tree)
{
	int	out;
	int	in;

	out = dup(1);
	in = dup(0);
	redirections(tree->cmdl, 0);
	(dup2(out, 1), close (out), dup2(in, 0), close (in));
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
