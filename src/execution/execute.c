/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/01 16:39:25 by aabouriz         ###   ########.fr       */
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
		//printf ("%d\n", global_ob.exit_statu);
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
		return (global_ob.exit_statu);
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

int	execute(t_ex_tree *tree)
{
	//printf ("<%s>\n", tree->cmdl->content[0]);
	if (tree->cmdl->type == e_and)
	{
		return (!execute(tree->left) && !execute(tree->right));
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
	return (1);
}
