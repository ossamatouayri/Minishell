/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 09:35:27 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/07 12:33:41 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*ptr;

	if (nmemb && size > (size_t)-1 / nmemb)
		return (NULL);
	ptr = (unsigned char *)ft_malloc(nmemb * size, 0);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, size * nmemb);
	return ((void *)ptr);
}
// int	main(void)
// {
// 	int	*ptr;

// 	ptr = ft_malloc (0);
// 	printf ("%p\n", ptr);
// 	printf ("%zu\n", sizeof (*ft_malloc (0)));

// 	free (ptr);
// }
