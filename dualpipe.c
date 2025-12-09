/*
Write a C program to implement interprocess communication using pipes.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>

#define MAX 100

int main()
{
    int filedes1[2], filedes2[2];
    pid_t pid;
    char parent_msg[MAX];
    char child_msg[MAX];
    char buffer[MAX];

    if (pipe(filedes1) < 0 || pipe(filedes2) < 0)
    {
        printf("Error creating pipes\n");
        exit(1);
    }

    pid = fork();

    if (pid < 0)
    {
        printf("Error creating child process\n");
        exit(1);
    }
    else if (pid > 0)
    {
        close(filedes1[0]);
        close(filedes2[1]);

        printf("[Parent] 🚀 Enter message to send to child: ");
        fgets(parent_msg, MAX, stdin);
        write(filedes1[1], parent_msg, strlen(parent_msg) + 1);
        printf("[Parent] 📤 Sent to child: %s", parent_msg);

        read(filedes2[0], buffer, MAX);
        printf("[Parent] 📥 Received from child: %s", buffer);

        close(filedes1[1]);
        close(filedes2[0]);
    }
    else
    {
        close(filedes1[1]);
        close(filedes2[0]);

        read(filedes1[0], buffer, MAX);
        printf("[Child] 📥 Received from parent: %s", buffer);

        printf("[Child] 🛠️  Enter reply to parent: ");
        fgets(child_msg, MAX, stdin);
        write(filedes2[1], child_msg, strlen(child_msg) + 1);
        printf("[Child] 📤 Sent to parent: %s", child_msg);

        close(filedes1[0]);
        close(filedes2[1]);
    }

    return 0;
}
/*
[Parent] 🚀 Enter message to send to child: Hello from parent!
[Parent] 📤 Sent to child: Hello from parent!
[Child] 📥 Received from parent: Hello from parent!
[Child] 🛠️  Enter reply to parent: Hello back, parent!
[Child] 📤 Sent to parent: Hello back, parent!
[Parent] 📥 Received from child: Hello back, parent!
*/