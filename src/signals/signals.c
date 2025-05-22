#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/wait.h>

void	handler(int sig)
{
	printf ("hahahahahaha\n");
	exit (33);
}

int	main(void)
{
	int	pid;

	pid = fork();
	if (pid == 0)
	{
		signal (SIGINT, handler);
		while (1)
		{
			sleep(1);
			printf ("Hello, World!\n");
		}
	}
	else
	{
		sleep (5);
		wait(NULL);
	//	kill (pid, SIGKILL);
	}
	return (0);
}
