/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/04/25 14:45:26 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	b_echo(char **args)
{
	int	is_option;
	int	put_new_line;
	int	s;
	int	c;

	is_option = TRUE;
	put_new_line = FALSE;
	s = 0;
	if (args[0] == NULL)
		printf ("\n");
	while (is_option == TRUE && args[s])
	{
		c = 0;
		if (args[s][c] == '-')
			c++;
		if (s == 0 && args[s][c] != 'n')
		{
			put_new_line = TRUE;
			break ;
		}
		while (args[s][c] == 'n')
			c++;
		if (args[s][c] != '\0')
		{
			if (s == 0)
				put_new_line = FALSE;
			is_option = FALSE;
			break ;
		}
		s++;
	}
	while (args[s] != NULL)
	{
		printf ("%s", args[s]);
		s++;
		if (args[s] != NULL)
			printf (" ");
	}
	if (put_new_line == TRUE)
		printf ("\n");
}
