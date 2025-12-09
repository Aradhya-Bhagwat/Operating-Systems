/*
Write a program to simulate Banker’s Algorithm for deadlock avoidance.
*/

#include <stdio.h>
#include <stdbool.h>

int main() 
{
    int n, m; 
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int max[n][m], allocation[n][m], need[n][m];
    int available[m], work[m], finish[n];
    printf("Enter the maximum demand matrix:\n");
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < m; j++) 
        {
            scanf("%d", &max[i][j]);
        }
    }
    printf("Enter the allocation matrix:\n");
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < m; j++) 
        {
            printf("Allocation for Process %d Resource %d: ", i, j);
            scanf("%d", &allocation[i][j]);
        }
    }
    printf("Enter the available resources:\n");
    for (int j = 0; j < m; j++) 
    {
        printf("Available instances of Resource %d: ", j);
        scanf("%d", &available[j]);
    }

    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < m; j++) 
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    printf("\nSafety Algorithm Execution:\n");

    for (int j = 0; j < m; j++) 
    {
        work[j] = available[j];
    }
    for (int i = 0; i < n; i++) 
    {
        finish[i] = 0;
    }

    int safeSeq[n], count = 0;
    bool found;

    while (count < n) 
    {
        found = false;
        for (int i = 0; i < n; i++) 
        {
            if (!finish[i]) 
            {
                int j;
                for (j = 0; j < m; j++) 
                {
                    if (need[i][j] > work[j])
                        break;
                }
                if (j == m) 
                {
                    for (int k = 0; k < m; k++)
                        work[k] += allocation[i][k];
                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = true;
                }
            }
        }
        if (!found) 
        {
            printf("System is NOT in a safe state.\n");
            return 0;
        }
    }

    printf("System is in a SAFE state.\nSafe sequence: ");
    for (int i = 0; i < n; i++) 
    {
        printf("P%d ", safeSeq[i]);
    }
    printf("\n");

    int reqProcess;
    printf("\nEnter the process number making a request (0-%d): ", n - 1);
    scanf("%d", &reqProcess);

    int request[m];
    printf("Enter the request for resources:\n");
    for (int j = 0; j < m; j++) 
    {
        printf("Request for Resource %d: ", j);
        scanf("%d", &request[j]);
    }

    for (int j = 0; j < m; j++) 
    {
        if (request[j] > need[reqProcess][j]) 
        {
            printf("Error: Process has exceeded its maximum claim.\n");
            return 0;
        }
    }

    for (int j = 0; j < m; j++) 
    {
        if (request[j] > available[j]) 
        {
            printf("Process must wait since resources are not available.\n");
            return 0;
        }
    }

    for (int j = 0; j < m; j++) 
    {
        available[j] -= request[j];
        allocation[reqProcess][j] += request[j];
        need[reqProcess][j] -= request[j];
    }

    for (int j = 0; j < m; j++) 
    {
        work[j] = available[j];
    }
    for (int i = 0; i < n; i++) 
    {
        finish[i] = 0;
    }

    count = 0;
    while (count < n) 
    {
        found = false;
        for (int i = 0; i < n; i++) 
        {
            if (!finish[i]) 
            {
                int j;
                for (j = 0; j < m; j++) 
                {
                    if (need[i][j] > work[j])
                        break;
                }
                if (j == m) 
                {
                    for (int k = 0; k < m; k++)
                        work[k] += allocation[i][k];
                    finish[i] = 1;
                    safeSeq[count++] = i;
                    found = true;
                }
            }
        }
        if (!found) 
        {
            printf("After request, system is NOT in a safe state. Request denied.\n");
            return 0;
        }
    }

    printf("Request can be granted. System remains in a SAFE state.\nNew safe sequence: ");
    for (int i = 0; i < n; i++) 
    {
        printf("P%d ", safeSeq[i]);
    }
    printf("\n");

    return 0;
}
/*
Enter number of processes: 5
Enter number of resources: 3
Enter the maximum demand matrix:
7
5
3
3
2
2
9
0
2
2
2
2
4
3
3
Enter the allocation matrix:
Allocation for Process 0 Resource 0: 0
Allocation for Process 0 Resource 1: 1
Allocation for Process 0 Resource 2: 0
Allocation for Process 1 Resource 0: 2
Allocation for Process 1 Resource 1: 0
Allocation for Process 1 Resource 2: 0
Allocation for Process 2 Resource 0: 3
Allocation for Process 2 Resource 1: 0
Allocation for Process 2 Resource 2: 2
Allocation for Process 3 Resource 0: 2
Allocation for Process 3 Resource 1: 1
Allocation for Process 3 Resource 2: 1
Allocation for Process 4 Resource 0: 0
Allocation for Process 4 Resource 1: 0
Allocation for Process 4 Resource 2: 2
Enter the available resources:
Available instances of Resource 0: 3
Available instances of Resource 1: 3
Available instances of Resource 2: 2

Safety Algorithm Execution:
System is in a SAFE state.
Safe sequence: P1 P3 P4 P0 P2

Enter the process number making a request (0-4): 3
Enter the request for resources:
Request for Resource 0: 1
Request for Resource 1: 1
Request for Resource 2: 0
Error: Process has exceeded its maximum claim.
*/