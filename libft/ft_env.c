/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 18:23:08 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/07 16:53:58 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_envp	**ft_env(t_envp *new, int is_clear)
{
	static t_envp	*lst;

	if (is_clear == 1)
	{
		ft_lstclear_env(&lst);
		return (NULL);
	}
	if (new)
	{
		ft_lstadd_back_env(&lst, new);
	}
	return (&lst);
}
