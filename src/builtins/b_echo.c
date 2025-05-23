/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/05/23 13:44:51 by blessed          ###   ########.fr       */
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

	put_new_line = FALSE;
	s = 0;
	if (args[0] == NULL)
		printf ("\n");
	skip_flag(&put_new_line, &s, &c, args);
	while (args[s] != NULL)
	{
		printf ("%s", args[s]);
		s++;
		if (args[s] != NULL)
			printf (" ");
	}
	if (put_new_line == TRUE)
		printf ("\n");
	g_ob.exit_statu = 0;
}
