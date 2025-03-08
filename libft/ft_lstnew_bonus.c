/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 15:17:03 by ostouayr          #+#    #+#             */
/*   Updated: 2024/10/30 15:17:03 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_cmdl	*ft_lstnew(char **content, char pre_op, char next_op)
{
	t_cmdl	*new;

	new = (t_cmdl *) malloc(sizeof(t_cmdl));
	if (!new)
		return (NULL);
	new->content = content;
	new->next = NULL;
	return (new);
}
