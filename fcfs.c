/*
To implement the following CPU scheduling algorithms in C/C++.
● Write a program to simulate the First Come First Serve (FCFS) CPU
  Scheduling algorithm.
*/

#include <stdio.h>

typedef struct Process
{   
    int id;
    int bt;
    int at;
    int ct;
    int wt;
    int tat;
} Process;

void sort(Process p[], int n) 
{
    for (int i = 0; i < n - 1; i++) 
    {
        for (int j = 0; j < n - i - 1; j++) 
        {
            if (p[j].at > p[j + 1].at) 
            {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void fcfs(Process p[], int n) 
{
    int time = 0;  

    for (int i = 0; i < n; i++) 
    {
        if (time < p[i].at) 
        {
            time = p[i].at; 
        }
        p[i].ct = time + p[i].bt;
        time = p[i].ct;

        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) 
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }

    float atat = 0, awt = 0;
    for (int i = 0; i < n; i++) 
    {
        awt += p[i].wt;
        atat += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f", awt / n);
    printf("\nAverage Turnaround Time = %.2f\n", atat / n);
}

int main() 
{
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    Process p[n];
    for (int i = 0; i < n; i++) 
    {
        p[i].id = i + 1;
        printf("Enter Burst Time of Process %d: ", i + 1);
        scanf("%d", &p[i].bt);
        printf("Enter Arrival Time of Process %d: ", i + 1);
        scanf("%d", &p[i].at);
    }

    sort(p, n);
    fcfs(p, n);

    return 0;
}

/*
Enter number of processes: 5
Enter Burst Time of Process 1: 2
Enter Arrival Time of Process 1: 2
Enter Burst Time of Process 2: 1
Enter Arrival Time of Process 2: 0
Enter Burst Time of Process 3: 3
Enter Arrival Time of Process 3: 2
Enter Burst Time of Process 4: 5
Enter Arrival Time of Process 4: 3
Enter Burst Time of Process 5: 5
Enter Arrival Time of Process 5: 4

Process AT      BT      CT      TAT     WT
P2      0       1       1       1       0
P1      2       2       4       2       0
P3      2       3       7       5       2
P4      3       5       12      9       4
P5      4       5       17      13      8

Average Waiting Time = 2.80
Average Turnaround Time = 6.00
*/