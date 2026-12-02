#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void (*my_signal(int signo, void (*handler)(int)))(int)
{
	struct sigaction act, oact;

	act.sa_handler = handler;
	sigemptyset(&act.sa_mask);
	act.sa_flags = 0;

	if (signo != SIGALRM)
		act.sa_flags |= SA_RESTART;
	if (sigaction(signo, &act, &oact) < 0)
		return SIG_ERR;

	return oact.sa_handler;
}

void alarmHandler(int signo)
{
	printf("Wake up\n");
	exit(0);
}

int main()
{
	my_signal(SIGALRM, alarmHandler);
	alarm(5);

	short i = 0;
	while (1){
		sleep(1);
		i++;
		printf("%d second\n", i);
	}
	printf("end\n");
	return 0;
}
