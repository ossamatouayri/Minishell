/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_isalnum.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 07:03:23 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/06 18:08:29 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_str_isalnum(char *s, int len)
{
	if (!s)
		return (0);
	while (*s && len)
	{
		if (!(ft_isalpha (*s) || ft_isdigit (*s) || *s == '_'))
			return (0);
		s++;
		len--;
	}
	return (1);
}
