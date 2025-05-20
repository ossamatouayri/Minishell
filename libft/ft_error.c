/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 09:35:27 by aabouriz          #+#    #+#             */
/*   Updated: 2025/05/19 18:45:35 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_error(char *error, int statu, int is_exit)
{
	ft_putendl_fd (error, 2);
	g_ob.exit_statu = statu;
	if (is_exit)
	{
		ft_lstclear_heap (&g_ob.heap);
		ft_lstclear_env (&g_ob.envlst);
		exit (statu);
	}
}
