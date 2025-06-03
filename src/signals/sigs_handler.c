/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sigs_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:47:10 by blessed           #+#    #+#             */
/*   Updated: 2025/06/03 13:41:02 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	normal_handler(void)
{
	g_ob.exit_statu = 130;
	write (1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	heredoc_handler(void)
{
	write (1, "\n", 1);
	ft_error(NULL, 130, 1);
}

void	handler(int sig)
{
	(void)sig;
	if (g_ob.mode == e_normal_mode)
		normal_handler();
	else if (g_ob.mode == e_heredoc_mode)
		heredoc_handler();
}
