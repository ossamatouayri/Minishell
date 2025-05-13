/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstwait_pid.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 15:52:38 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/13 19:11:01 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstwait_pid(t_pid *lst, int *stat)
{
	while (lst)
	{
		printf ("hi\n");
		waitpid (lst->pid, stat, 0);
		lst = lst->next;
	}
}
