/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 23:19:12 by blessed           #+#    #+#             */
/*   Updated: 2025/06/06 11:46:13 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int		exit_statu;

int	is_allspaces(char *str)
{
	while (*str == 32 || (*str >= 9 && *str <= 13))
		str++;
	if (!*str)
		return (1);
	return (0);
}

void	ft_exiter(t_mini *mini)
{
	rl_clear_history();
	ft_putendl_fd ("exit", 1);
	ft_lstclear_heap (&mini->heap);
	ft_lstclear_env (&mini->envlst);
	exit(exit_statu);
}

static void	promt(t_promt_vars *prmtv, t_mini *mini)
{
	t_pid		*pids;

	prmtv->line = readline("minishell$ ");
	if (!prmtv->line)
		ft_exiter(mini);
	if (!is_allspaces(prmtv->line))
		add_history(prmtv->line);
	prmtv->cmd_args = advanced_split(prmtv->line, "&|<>()");
	if (prmtv->cmd_args)
	{
		prmtv->cmds = NULL;
		creat_linked_list(&prmtv->cmds, prmtv->cmd_args, prmtv->line);
		if (prmtv->cmds && check_syntax_error(&prmtv->cmds, prmtv->line))
		{
			prmtv->cmds = NULL;
			recreat_linked_list(&prmtv->cmds, prmtv->line, prmtv->cmd_args);
			if (creat_her_docs(&prmtv->cmds) == -1)
				return ;
			prmtv->tree = set_cmdl_in_tree(prmtv->cmds);
			pids = NULL;
			execute(prmtv->tree, &pids, mini);
			(ft_lstwait_pid(pids), signal(SIGINT, handler));
		}
	}
}

int	main(int ac, char **av, char **envp)
{
	t_promt_vars	promt_vars;
	t_mini			mini;

	(void)ac;
	(void)av;
	mini.envlst = NULL;
	creat_env(envp, &mini.envlst);
	signal (SIGQUIT, SIG_IGN);
	signal (SIGINT, normal_handler);
	promt_vars.line = NULL;
	promt_vars.tree = NULL;
	promt_vars.cmd_args = NULL;
	promt_vars.cmds = NULL;
	while (1)
	{
		promt(&promt_vars, &mini);
		(free(promt_vars.line), ft_lstclear_heap (&mini.heap));
	}
}
