/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp_super.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 20:12:07 by blessed           #+#    #+#             */
/*   Updated: 2025/05/22 15:14:06 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strcmp_super(char *s1, char *s2)
{
	int	a;
	int	b;
	int	lento;

	a = 0;
	b = 0;
	while (s1[a])
	{
		while (s1[a] == '*' && s2[b])
		{
			while (s1[a + 1] == '*')
				a++;
			lento = ft_strlenuntil(s1 + a + 1, '*');
			if (s1[a + 1] && !ft_strncmp(s1 + a + 1, s2 + b, lento))
			{
				a += lento + 1;
			}
			b++;
		}
		while (s1[a] == '*')
			a++;
		lento = ft_strlenuntil(s1 + a, '*');
		if (!s1[a] && !s2[b])
			return (0);
		if (!ft_strncmp(s1 + a, s2 + b, lento))
		{
			a += lento + 1;
			b += lento + 1;
		}
		else
			return (-1);
	}
	return (-1);
}
