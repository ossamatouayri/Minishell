/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/30 15:45:43 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_global_ob	global_ob;

int	main(int ac, char **av, char **envp)
{
	char	*line;
	char	**cmd_args;
	t_cmdl *cmds;
	(void)ac;
	(void)av;
	(void)envp;

	cmds = NULL;
	global_ob.list_envs = NULL;
	creat_env(envp, &global_ob.list_envs);
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			rl_clear_history();
			exit(EXIT_SUCCESS);
		}
		add_history(line);
		cmd_args = advanced_split(line, "&|<>()");
		if (cmd_args)
		{
			creat_linked_list(&cmds, cmd_args, line);
			if (cmds && check_syntax_error(&cmds, line))
			{
				//expands_commands(&cmds);
			}
		}
		t_ex_tree *tree;
		tree = set_cmdl_in_tree(cmds);
		printf ("%s\n", tree->cmdl->content[0]);
		printf ("%s\n", tree->left->cmdl->content[0]);
		printf ("%s\n", tree->right->cmdl->content[0]);
		printf ("%s\n", tree->right->left->cmdl->content[0]);
		printf ("%s\n", tree->right->left->left->cmdl->content[0]);
		printf ("%s\n", tree->right->left->right->cmdl->content[0]);
		printf ("%s\n", tree->right->right->cmdl->content[0]);
		// handdle_builtins(cmds->content);
		free(line);
		ft_lstclear(&cmds, ft_free_matrix);
		// ft_free_matrix(cmds->content);
	}
	return (0);
}
