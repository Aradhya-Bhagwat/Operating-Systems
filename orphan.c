/*
Write a program using fork to create a child process. Then, make that child process as
Orphan Process
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

pid_t num_pid;
int main()
{
	num_pid = fork();
	if (num_pid > 0)
	{
		printf("Parent Process ID : %d\n", getpid());
        printf("Child Process ID : %d", num_pid);
	}
	else if (num_pid == 0)
	{
        sleep(10);
        printf("Parent Process ID : %d\n", getpid());
		printf("The child process id is : %d\n", getppid());
	}
	return(0);
} 

/*
 Parent Process ID : 1140
 Child Process ID : 1143% 
 User OSLab % Parent Process ID : 1143
 The child process id is : 1
*/
