/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_exit.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:22:03 by blessed           #+#    #+#             */
/*   Updated: 2025/06/04 16:52:18 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	is_numeric(char *number)
{
	if (*number == '-' || *number == '+')
		number++;
	if (ft_isdigit(*number) == FALSE)
		return (FALSE);
	if (ft_strlen(number) > 19)
		return (FALSE);
	while (*number)
	{
		if (ft_isdigit(*number) == FALSE)
			return (FALSE);
		number++;
	}
	return (TRUE);
}

static unsigned long	ft_atoul(const char *str)
{
	unsigned long	nbr;
	int				sign;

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

void	free_all(void)
{
	ft_lstclear_env(&g_ob.envlst);
	ft_lstclear_heap(&g_ob.heap);
}

void	b_exit(char **args)
{
	unsigned long	number;

	if (!args[0])
	{
		free_all();
		ft_putendl_fd ("exit", 2);
		exit (g_ob.exit_statu);
	}
	number = ft_atoul(args[0]);
	if (is_numeric(args[0]) == FALSE || number > 9223372036854775807UL)
	{
		ft_putendl_fd("Error: exit: numeric argument required", 2);
		free_all();
		ft_putendl_fd ("exit", 2);
		exit (2);
	}
	if (args[1] != NULL)
	{
		ft_putendl_fd("Error: exit: too many arguments", 2);
		g_ob.exit_statu = 1;
		return ;
	}
	free_all();
	ft_putendl_fd ("exit", 2);
	exit ((unsigned char)number);
}
