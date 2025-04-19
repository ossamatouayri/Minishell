#include <iostream>
#include <string.h>
using namespace std;

# define TRUE 1
# define FALSE 0
# define EQUAL 0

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

int x;

void change_x();

int	main(int argc, char **argv)
{
	unsigned long	number;

	x = 5;
	change_x();
	cout << x << endl;
	return (0);
}
