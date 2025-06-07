#include <stdio.h>

int	*var(int val)
{
	static int	stc;

	if (val != -1)
		stc = val;
	return (&stc);
}

int	main(void)
{
	int	*ptr;

	ptr = var(2);
	(*ptr)++;
	printf ("\n\t%d\n\n", *(var(-1)));
}