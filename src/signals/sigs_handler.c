/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sigs_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:47:10 by blessed           #+#    #+#             */
/*   Updated: 2025/05/28 13:42:19 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	normal_handler(int sig)
{
	g_ob.signal = sig;
	g_ob.exit_statu = 130;
	rl_replace_line("", 0);
	rl_on_new_line();
	write (1, "\n", 1);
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
	else if (g_ob.mode == e_child_mode)
		signal(SIGINT, SIG_DFL);
}
