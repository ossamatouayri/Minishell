/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_charger.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/19 22:31:41 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_between_paren(t_cmdl *cmdl)
{
	int	pcounter;
	int	found;

	pcounter = 0;
	found = FALSE;
	if (cmdl->type != e_open)
		return (FALSE);
	while (cmdl)
	{
		if (cmdl->type == e_open)
			pcounter++;
		else if (cmdl->type == e_close)
			pcounter--;
		if (pcounter != 0)
			found = TRUE;
		if (found == TRUE && pcounter == FALSE && cmdl->next != NULL)
			return (FALSE);
		cmdl = cmdl->next;
	}
	return (TRUE);
}

void	put_divition(t_tree *tree, t_cmdl **cmdl, t_cmdl *saver, int *found)
{
	int	pcounter;

	pcounter = 0;
	while ((*cmdl))
	{
		if ((*cmdl)->type == e_open)
			pcounter++;
		else if ((*cmdl)->type == e_close)
			pcounter--;
		if (pcounter == 0 && ((*cmdl)->type == e_or || (*cmdl)->type == e_and))
		{
			*found = TRUE;
			tree->cmdl = (*cmdl);
		}
		(*cmdl) = (*cmdl)->next;
	}
	divide_by_pipe(tree, cmdl, saver, found);
}

t_halfs	divide(int *found, t_cmdl *saver, t_cmdl **cmdl, t_tree *tree)
{
	t_halfs	halfs;

	halfs.right_half = NULL;
	halfs.left_half = NULL;
	if (*found == TRUE)
	{
		(*cmdl) = saver;
		halfs.right_half = ft_lstnew_tree(tree->cmdl->next);
		halfs.left_half = ft_lstnew_tree((*cmdl));
		while ((*cmdl)->next != tree->cmdl)
			(*cmdl) = (*cmdl)->next;
		(*cmdl)->next = NULL;
	}
	return (halfs);
}

t_halfs	divide_cmdl(t_cmdl *cmdl, t_tree *tree, int *found)
{
	t_halfs	halfs;
	t_cmdl	*saver;

	saver = cmdl;
	halfs.right_half = NULL;
	halfs.left_half = NULL;
	saver = cmdl;
	if (is_between_paren(cmdl))
	{
		cmdl = cmdl->next;
		saver = cmdl;
		while (cmdl->next->next)
			cmdl = cmdl->next;
		cmdl->next = NULL;
		cmdl = saver;
	}
	tree->cmdl = cmdl;
	put_divition(tree, &cmdl, saver, found);
	halfs = divide(found, saver, &cmdl, tree);
	return (halfs);
}

t_tree	*set_cmdl_in_tree(t_cmdl *cmdl)
{
	t_tree	*tree;
	t_halfs	halfs;
	int		found;

	found = FALSE;
	if (cmdl == NULL)
		return (NULL);
	tree = ft_lstnew_tree(NULL);
	halfs = divide_cmdl(cmdl, tree, &found);
	if (found == TRUE)
	{
		tree->left = set_cmdl_in_tree(halfs.left_half->cmdl);
		tree->right = set_cmdl_in_tree(halfs.right_half->cmdl);
	}
	return (tree);
}
