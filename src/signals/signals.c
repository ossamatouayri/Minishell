#include <unistd.h>
#include <stdio.h>
#include <signal.h>

int	main(void)
{
	int	pid;

	pid = fork();
	if (pid == 0)
	{
		while (1)
		{
			sleep(1);
			printf ("Hello, World!\n");
		}
	}
	else
	{
		sleep (5);
		kill (pid, SIGKILL);
	}
	return (0);
}
