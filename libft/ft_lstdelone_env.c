/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone_env.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/05 10:57:12 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/19 18:48:56 by blessed          ###   ########.fr       */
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
