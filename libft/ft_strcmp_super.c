/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp_super.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 20:12:07 by blessed           #+#    #+#             */
/*   Updated: 2025/05/20 13:57:24 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	skip_astrict(char *s1, char *s2, int *a, int *b)
{
	int	lento;

	while (s1[(*a)] == '*' && s2[(*b)])
	{
		while (s1[(*a) + 1] == '*')
			(*a)++;
		lento = ft_strlenuntil(s1 + (*a) + 1, '*');
		if (s1[(*a) + 1] && !ft_strncmp(s1 + (*a) + 1, s2 + (*b), lento))
		{
			(*a) += lento + 1;
			(*b) += lento;
		}
		else
			(*b)++;
	}
}

int	ft_strcmp_super(char *s1, char *s2)
{
	int	a;
	int	b;
	int	lento;

	a = 0;
	b = 0;
	while (s1[a])
	{
		skip_astrict(s1, s2, &a, &b);
		while (s1[a] == '*')
			a++;
		lento = ft_strlenuntil(s1 + a, '*');
		if (!s1[a] && !s2[b])
			return (0);
		if (!ft_strncmp(s1 + a, s2 + b, lento))
		{
			a += lento;
			b += lento;
		}
		else
			return (-1);
	}
	return (-1);
}
