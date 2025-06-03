/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstwait_pid.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 15:52:38 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/03 19:21:57 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstwait_pid(t_pid *lst)
{
	int	stat;

	signal(SIGINT, SIG_IGN);
	while (lst)
	{
		waitpid (lst->pid, &stat, 0);
		if (WTERMSIG(stat) == SIGINT)
		{
			g_ob.exit_statu = 130;
			write(1, "\n", 1);
			return ;
		}
		else if (WTERMSIG(stat) == SIGQUIT)
		{
			g_ob.exit_statu = 131;
			write(2, "Quit (core dumped)\n", 19);
			return ;
		}
		else
			g_ob.exit_statu = WEXITSTATUS (stat);
		lst = lst->next;
	}
}
