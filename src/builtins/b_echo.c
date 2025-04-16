/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/04/16 15:49:46 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


void	b_echo(char **args)
{
	int	is_option;
	int	put_new_line;
	int	s;
	int	c;

	is_option = TRUE;
	put_new_line = TRUE;
	s = 0;
	if (args[0] == NULL)
		printf ("\n");
	while (is_option == TRUE && args[s])
	{
		c = 0;
		if (args[s][c] == '-')
			c++;
		while (args[s][c] == 'n')
			c++;
		if (args[s][c] == '\0')
		{
			if (s == 1)
				put_new_line = FALSE;
		}
		else
		{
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
