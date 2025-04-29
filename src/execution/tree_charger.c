/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree_charger.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 00:05:22 by ostouayr          #+#    #+#             */
/*   Updated: 2025/04/29 09:08:27 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

typedef struct s_halfs
{
	t_ex_tree	*left_half;
	t_ex_tree	*right_half;
}	t_halfs;

t_ex_tree	*ft_lstnew_tree()
{
	t_envp	*new;

	new = (t_envp *) malloc(sizeof(t_envp));
	if (!new)
		return (NULL);
	new->key = key;
	new->value = value;
	new->next = NULL;
	return (new);
}

void	tree_charger(t_cmdl *cmds)
{
	t_cmdl	*iter;
	t_cmdl	*node;
	int		p_counter;

	iter = cmds;
	node = NULL;
	p_counter = 0;
	while (iter)
	{
		if (!ft_strncmp(iter->content[0], "(", 2))
			p_counter++;
		if (!ft_strncmp(iter->content[0], ")", 2))
			p_counter--;
		if (!p_counter && (!ft_strncmp(iter->content[0], "||", 3) || !ft_strncmp(iter->content[0], "&&", 3)))
			node = iter;
		iter = iter->next;
	}

}

t_ex_tree *set_cmdl_in_tree(string equation)
{
	t_ex_tree *tree;
	t_halfs halfs;
	bool found = false;

	tree =
	halfs = divide_cmdl(equation, tree, found);
	if (found == true)
	{
		tree->left = set_equation_in_tree(halfs.left_half);
		tree->right = set_equation_in_tree(halfs.right_half);
	}
	return (tree);
}
