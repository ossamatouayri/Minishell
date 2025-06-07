/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 09:35:27 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/07 16:51:14 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_error(char *error, int statu, int is_exit)
{
	ft_putendl_fd (error, 2);
	exit_statu = statu;
	if (is_exit)
	{
		ft_malloc(0, 1);
		ft_env(NULL, 1);
		exit (statu);
	}
}
