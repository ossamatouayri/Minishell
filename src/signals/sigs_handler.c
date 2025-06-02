/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sigs_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:47:10 by blessed           #+#    #+#             */
/*   Updated: 2025/06/02 14:22:47 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	normal_handler(int sig)
{
	g_ob.signal = sig;
	g_ob.exit_statu = 130;
	write (1, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

void	heredoc_handler(int sig)
{
	g_ob.signal = sig;
	g_ob.exit_statu = 130;
	write (1, "\n", 1);
	close(0);
}

void	handler(int sig)
{
	(void)sig;
	if (g_ob.mode == e_normal_mode)
		normal_handler(sig);
	else if (g_ob.mode == e_heredoc_mode)
		heredoc_handler(sig);
}
