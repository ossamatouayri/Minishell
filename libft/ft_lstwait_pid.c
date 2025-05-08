/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstwait_pid.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 15:52:38 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/08 19:11:30 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstwait_pid(t_pid *lst, int *stat)
{
	if (!lst)
		return ;
	while (lst)
	{
		waitpid (lst->pid, stat, 0);
		lst = lst->next;
	}
}
