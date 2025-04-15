/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/04/15 15:11:11 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_numeric(char *number)
{
	if (*number == '-' || *number == '+')
		number++;
	if (ft_isdigit(*number) == FALSE)
		return (FALSE);
	while (*number)
	{
		if (ft_isdigit(*number) == FALSE)
			return (FALSE);
		number++;
	}
	return (TRUE);
}

static long	ft_atoull(const char *str)
{
	int	nbr;
	int	sign;

	if (!str)
		return (0);
	nbr = 0;
	sign = 1;
	while (*str == 32 || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-')
	{
		sign *= -1;
		str++;
	}
	else if (*str == '+')
		str++;
	while (*str >= '0' && *str <= '9')
	{
		nbr = (nbr * 10) + *str - '0';
		str++;
	}
	return (nbr * sign);
}

void	b_exit(char **args, int exit_statue)
{
	if (!args[0])
	{
		// free all
		exit (exit_statue);
	}
	if (ft_strlen(args[0]) > 19 || is_numeric(args[0]) == false)
	{
		ft_putendl_fd("Error: exit: numeric argument required", 2);
		// free all
		exit (2);
	}
	if (args[1])
	{
		ft_putendl_fd("Error: exit: too many arguments", 2);
		// set exit statue to 1
	}
}
