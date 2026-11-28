#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#define SLEEP_TIME 1

int main(int argc, char *argv[])
{
	int n = 0;
	printf("PID: %ld\n", (long)getpid());
	/* Sleep for SLEEP_TIME seconds. */
	sleep(SLEEP_TIME);
	while (1) {
		sleep(SLEEP_TIME);
		/* break after a few iterations (too many processes) */
		// 3 is way too fast for my slow hands in manual testing and more than that breaks my computer.
		if (n++ > 10)
			exit(0);
		printf("Forked! PID: %d\n", fork());
	}
	return 0;
}