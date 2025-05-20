/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlenuntil.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 07:15:01 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/19 20:58:53 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlenuntil(const char *s, char to)
{
	size_t	len;

	if (!s)
		return (-1);
	len = 0;
	while (s[len] && s[len] != to)
		len++;
	return (len);
}
