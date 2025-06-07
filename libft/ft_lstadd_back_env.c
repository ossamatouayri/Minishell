/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_env.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 18:23:08 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/07 14:49:24 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_envp	**ft_lstadd_back_env(t_envp *new, int is_clear)
{
	static t_envp	*lst;
	t_envp			*last;

	if (is_clear == 1)
	{
		ft_lstclear_env(&lst);
		return (NULL);
	}
	if (new)
	{
		if (!lst)
		{
			lst = new;
			return (&lst);
		}
		last = ft_lstlast_env(lst);
		last->next = new;
	}
	return (&lst);
}
