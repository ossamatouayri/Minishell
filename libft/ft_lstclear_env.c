/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_env.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/06 18:37:59 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/19 18:48:47 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear_env(t_envp **lst)
{
	t_envp	*current;
	t_envp	*tmp;

	if (!lst || !*lst)
		return ;
	current = *lst;
	while (current)
	{
		tmp = current;
		current = current->next;
		printf ("-> %s\n", tmp->key);
		ft_lstdelone_env(tmp);
	}
	*lst = NULL;
}
