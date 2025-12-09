/*
Write a program using fork to create a child process. Then, make that child process as
Zombie process
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

pid_t pid;
int main()
{
	pid = fork();
	if (pid < 0)
	{
		printf("Error executing the fork");
	}
	else if (pid == 0)
	{
		printf("The child process id is : %d\n", getpid());
	}
	else
	{
        sleep(10);
        printf("**** Parent\n");
        system("ps -axj | tail");
	}
	exit(0);
} 

/*
The child process id is : 6028
**** Parent
sdc-user          6021     1  6021      0    1 S      ??    0:00.09 /System/Library/Frameworks/CoreServices.framework/Frameworks/Metadata.com.apple.mdworker.shared
sdc-user          6022     1  6022      0    1 S      ??    0:00.10 /System/Library/Frameworks/CoreServices.framework/Frameworks/Metadata.com.apple.mdworker.shared
root               110     1   110      0    0 Ss+    ??    0:00.05 /usr/libexec/remoted
root              5589  5588  5589      0    0 Ss   s000    0:00.01 login -pf sdc-user
sdc-user          5590  5589  5590      0    1 S    s000    0:00.10 -zsh
sdc-user          6027  5590  6027      0    1 S+   s000    0:00.01 ./a.out
sdc-user          6028  6027  6027      0    1 Z+   s000    0:00.00 <defunct> 
sdc-user          6030  6027  6027      0    1 S+   s000    0:00.01 sh -c ps -axj | tail
root              6031  6030  6027      0    1 R+   s000    0:00.00 ps -axj
sdc-user          6032  6030  6027      0    1 S+   s000    0:00.00 tail
*/
//Defunct shows the child process is a zombie process.