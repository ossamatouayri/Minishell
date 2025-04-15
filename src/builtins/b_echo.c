/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_echo.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/04/15 20:35:34 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


void	b_echo(char **args)
{
	int	is_option;
	int	put_new_line;

	is_option = true;
	put_new_line = FALSE;
	if (args[0] == NULL)
		ft_putendl_fd("", 1);
	while (is_option && *args)
	{
		if ()
	}
}
