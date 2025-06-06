/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 09:35:27 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/06 12:18:55 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_malloc(size_t size, int is_clear)
{
	static t_heap	*heap;
	unsigned char	*ptr;

	if (is_clear == 1)
	{
		ft_lstclear_heap(&heap);
		return (NULL);
	}
	ptr = (unsigned char *)malloc(size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, size);
	ft_lstadd_back_heap(&heap, ft_lstnew_heap(ptr));
	return ((void *)ptr);
}
