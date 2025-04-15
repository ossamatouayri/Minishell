#include <iostream>
#include <string.h>
using namespace std;

static int	is_numeric(char *number)
{
	if (*number == '-' || *number == '+')
		number++;
	if (strlen(number) > 19)
		return (0);
	if (isdigit(*number) == 0)
		return (0);
	while (*number)
	{
		if (isdigit(*number) == 0)
			return (0);
		number++;
	}
	return (1);
}

static unsigned long	ft_atoul(const char *str)
{
	unsigned long	nbr;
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

void	b_exit(char **args, int global_statue)
{
	unsigned long	number;

	if (!args[0])
	{
		// free all
		exit (global_statue);
	}
	number = ft_atoul(args[0]);
	if (is_numeric(args[0]) == 0 || number > 9223372036854775807UL)
	{
		//putendl_fd("Error: exit: numeric argument required", 2);
		// free all
		exit (2);
	}
	if (args[1])
	{
		// ft_putendl_fd("Error: exit: too many arguments", 2);
		// set exit statue to 1
		exit (3);
	}
	// free all
	exit ((unsigned char)number);
}

int	main(int argc, char **argv)
{
	unsigned long	number;

	b_exit(argv + 1, 130);
	return (0);
}
