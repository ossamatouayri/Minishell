/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone_bonus_env.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 10:57:12 by aabouriz          #+#    #+#             */
/*   Updated: 2025/04/19 14:52:47 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone_env(t_envp *lst)
{
	if (lst)
	{
		if (lst->key)
		{
			free(lst->key);
			lst->key = NULL;
		}
		if (lst->value)
		{
			free(lst->value);
			lst->value = NULL;
		}
		free(lst);
	}
}
