/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_charger.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/17 12:08:46 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

typedef struct s_halfs
{
	t_ex_tree	*left_half;
	t_ex_tree	*right_half;
}	t_halfs;

t_ex_tree	*ft_lstnew_tree(t_cmdl *node_cmdl)
{
	t_ex_tree	*new;

	new = (t_ex_tree *) ft_malloc(sizeof(t_ex_tree));
	if (!new)
		return (NULL);
	new->cmdl = node_cmdl;
	new->left = NULL;
	new->right = NULL;
	return (new);
}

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

t_halfs	divide_cmdl(t_cmdl *cmdl, t_ex_tree *tree, int *found)
{
	t_halfs halfs;
	t_cmdl *saver;
	int pcounter = 0;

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
	while (cmdl)
	{
		if (cmdl->type == e_open)
			pcounter++;
		else if (cmdl->type == e_close)
			pcounter--;
		if (pcounter == 0 && (cmdl->type == e_or || cmdl->type == e_and))
		{
			*found = TRUE;
			tree->cmdl = cmdl;
		}
		cmdl = cmdl->next;
	}
	if (!*found)
	{
		cmdl = saver;
		while (cmdl)
		{
			if (cmdl->type == e_open)
				pcounter++;
			else if (cmdl->type == e_close)
				pcounter--;
			if (pcounter == 0 && cmdl->type == e_pipe)
			{
				*found = TRUE;
				tree->cmdl = cmdl;
			}
			cmdl = cmdl->next;
		}
	}
	if (*found == TRUE)
	{
		cmdl = saver;
		halfs.right_half = ft_lstnew_tree(tree->cmdl->next);
		halfs.left_half = ft_lstnew_tree(cmdl);
		while (cmdl->next != tree->cmdl)
			cmdl = cmdl->next;
		cmdl->next = NULL;
	}
	return (halfs);
}

t_ex_tree *set_cmdl_in_tree(t_cmdl *cmdl)
{
	t_ex_tree *tree;
	t_halfs halfs;
	int found = FALSE;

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
