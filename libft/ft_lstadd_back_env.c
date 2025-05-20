/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back_env.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 18:23:08 by ostouayr          #+#    #+#             */
/*   Updated: 2025/05/19 18:46:59 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back_env(t_envp **lst, t_envp *new)
{
	t_envp	*last;

	if (lst && new)
	{
		if (!*lst)
		{
			*lst = new;
			return ;
		}
		last = ft_lstlast_env(*lst);
		last->next = new;
	}
}
