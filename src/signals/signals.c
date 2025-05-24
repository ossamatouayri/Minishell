#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/wait.h>

void	handler(int sig)
{
	printf ("hahahahahaha\n");
}

void	mhandler(int sig)
{
	/*Do nothing*/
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
			char c;
			printf ("enter\n-> ");
			scanf ("%c", &c);
			printf ("Entered\n");
		}
	}
	else
	{
		signal (SIGINT, mhandler);
		wait(NULL);
	//	kill (pid, SIGKILL);
	}
	return (0);
}
