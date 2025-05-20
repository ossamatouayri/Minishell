/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_heap.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 18:41:33 by blessed           #+#    #+#             */
/*   Updated: 2025/05/19 18:41:34 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back_heap(t_heap **lst, t_heap *new)
{
	t_heap	*last;

	if (lst && new)
	{
		if (!*lst)
		{
			*lst = new;
			return ;
		}
		last = ft_lstlast_heap(*lst);
		last->next = new;
	}
}
