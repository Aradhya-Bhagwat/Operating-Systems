/*
Write a C program to implement interprocess communication using pipes.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#define MAX 20

int main()
{
    int filedes[2], n;  
    pid_t pid;
    char string[MAX];
    char line[MAX];

    printf("[Parent] 🚀 Preparing to send message through the pipe: ");
    fgets(string, sizeof(string), stdin);
    if (pipe(filedes) < 0)
    {
        printf("Error creating the pipe");
        exit(1);
    }

    pid = fork();
    if (pid < 0)
    {
        printf("Fork failed");
        exit(1);
    }
    else if (pid > 0)  
    {
        close(filedes[0]); 
        write(filedes[1], string, strlen(string) + 1); 
        close(filedes[1]);
    }
    else 
    {
        close(filedes[1]); 
        n = read(filedes[0], line, MAX);
        line[n] = '\0';  
        printf("[Child] 📬 Received message from parent: %s", line);
        close(filedes[0]); 
    }
    return 0;
}

/*
[Parent] 🚀 Preparing to send message through the pipe: Hello World
[Child] 📬 Received message from parent: Hello World
*/