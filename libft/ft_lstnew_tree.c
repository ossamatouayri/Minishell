/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_tree.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 17:37:14 by blessed           #+#    #+#             */
/*   Updated: 2025/06/06 12:22:18 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_tree	*ft_lstnew_tree(t_cmdl *node_cmdl)
{
	t_tree	*new;

	new = (t_tree *) ft_malloc(sizeof(t_tree), 0);
	if (!new)
		return (NULL);
	new->cmdl = node_cmdl;
	new->left = NULL;
	new->right = NULL;
	return (new);
}
