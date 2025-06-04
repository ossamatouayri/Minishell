/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/06/04 10:53:30 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	skip_flag(int *pnl, int *s, int *c, char **args)
{
	while (args[(*s)])
	{
		*c = 0;
		if (args[(*s)][*c] == '-')
			(*c)++;
		if ((*s) == 0 && args[(*s)][(*c)] != 'n')
		{
			*pnl = TRUE;
			break ;
		}
		while (args[(*s)][(*c)] == 'n')
			(*c)++;
		if (args[(*s)][(*c)] != '\0')
		{
			if ((*s) == 0)
				*pnl = FALSE;
			break ;
		}
		(*s)++;
	}
}

void	b_echo(char **args)
{
	int	put_new_line;
	int	s;
	int	c;
	int	stat;

	put_new_line = FALSE;
	s = 0;
	if (args[0] == NULL)
		stat = printf ("\n");
	skip_flag(&put_new_line, &s, &c, args);
	while (args[s] != NULL)
	{
		stat = printf ("%s", args[s]);
		s++;
		if (args[s] != NULL)
			stat = printf (" ");
	}
	if (put_new_line == TRUE)
		stat = printf ("\n");
	g_ob.exit_statu = 0;
	if (stat == -1)
	{
		ft_putendl_fd("echo: write error: couldn't write", 2);
		g_ob.exit_statu = 1;
	}
}
