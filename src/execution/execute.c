/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/19 18:05:16 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	redirections(t_cmdl *cmdl, int is_exit)
{
	struct stat	mode;

	int (fd), (statu);
	statu = 0;
	while (cmdl && statu == 0)
	{
		if (cmdl->next != NULL && cmdl->next->type == e_file && cmdl->next->content[1] != NULL)
			return (ft_cerror ("bash: ", "ambiguous redirect", 1, is_exit), -1);
		if (cmdl->type == e_redirect && cmdl->token_type == e_in)
		{
			stat(cmdl->next->content[0], &mode);
			fd = open (cmdl->next->content[0], O_RDONLY);
			if (S_ISDIR(mode.st_mode))
				errno = EISDIR;
			if (fd == -1 || errno == EISDIR)
				return (ft_perror(cmdl->next->content[0], 1, is_exit), -1);
			(dup2(fd, 0), close (fd));
		}
		else if (cmdl->type == e_redirect && cmdl->token_type == e_out)
			statu = truncater(cmdl, is_exit);
		else if (cmdl->type == e_redirect && cmdl->token_type == e_appand)
			statu = appender(cmdl, is_exit);
		else if (cmdl->type == e_redirect && cmdl->token_type == e_heredoc)
			(dup2(cmdl->fd, 0), close (cmdl->fd));
		cmdl = cmdl->next;
	}
	return (statu);
}

int	execute_builtin(t_cmdl *cmdl, int is_exit)
{
	int	out;
	int	in;

	out = dup(1);
	in = dup(0);
	if (redirections(cmdl, is_exit) != 0)
		return (exit_statu);
	f_expand_commands(&cmdl, *ft_env(NULL, 0));
	(expand_wildcard(&cmdl), remove_quotes(&cmdl));
	if (cmdl->builtin_type == e_export)
		b_export(cmdl->content + 1);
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
	(dup2(out, 1), close (out), dup2(in, 0), close (in));
	return (exit_statu);
}

int	run_cmd(t_cmdl *cmdl, char **cmd_args, t_pid **pids)
{
	int		pid;
	char	*cmd;
	char	**env;

	pid = fork();
	if (pid == 0)
	{
		if (cmd_args[0] == NULL)
			ft_error(NULL, 0, 1);
		redirections(cmdl, 1);
		cmd = validate_cmd(cmd_args[0]);
		env = creat_2d_env(*ft_env(NULL, 0));
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (execve(cmd, cmd_args, env) == -1)
		{
			ft_perror(cmd, 126, 1);
		}
	}
	ft_lstadd_back_pid(pids, ft_lstnew_pid(pid));
	return (exit_statu);
}

int	execute(t_tree *tree, t_pid **pids)
{
	if (tree->cmdl->type == e_redirect)
		sorter(&(tree->cmdl));
	if (tree->cmdl->type == e_and || tree->cmdl->type == e_or)
	{
		(execute(tree->left, pids), ft_lstwait_pid(*pids));
		*pids = NULL;
		signal(SIGINT, normal_handler);
		if (tree->cmdl->type == e_and && exit_statu == 0)
			execute(tree->right, pids);
		else if (tree->cmdl->type == e_or && exit_statu != 0 && \
			exit_statu != 130 && exit_statu != 131)
			execute(tree->right, pids);
		return (exit_statu);
	}
	else if (tree->cmdl->type == e_pipe)
		return (piping(tree, pids), exit_statu);
	if (tree->cmdl->type == e_builtin)
		return (handle_builtins(tree, pids));
	f_expand_commands(&tree->cmdl, *ft_env(NULL, 0));
	(expand_wildcard(&tree->cmdl), remove_quotes(&tree->cmdl));
	if (tree->cmdl->type == e_cmd)
		return (run_cmd(tree->cmdl, tree->cmdl->content, pids));
	else if (tree->cmdl->type == e_redirect)
		return (redirect(tree));
	return (exit_statu = 1, 1);
}
