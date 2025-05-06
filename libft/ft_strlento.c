/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlento.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 07:15:01 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/06 17:03:09 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlento(const char *s, char to)
{
	size_t	len;

	if (!s)
		return (-1);
	len = 0;
	while (s[len] && s[len] != to)
		len++;
	return (-1);
}
