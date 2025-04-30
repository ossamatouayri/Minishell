/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/30 19:16:10 by aabouriz         ###   ########.fr       */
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
	return (0);
}

int	execute(t_ex_tree *tree)
{
	if (tree->cmdl->type == e_and)
	{
		return (!execute(tree->left) && !execute(tree->right));
	}
	else if (tree->cmdl->type == e_or)
	{
		return (!execute(tree->left) || !execute(tree->right));
	}
	else if (tree->cmdl->type == e_pipe)
	{
		// to do
	}
	else if (tree->cmdl->type == e_builtin)
	{
		return (execute_builtin(tree->cmdl));
	}
	return (0);
}
