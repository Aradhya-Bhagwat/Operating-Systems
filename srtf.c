/*
Write a  program to simulate the Shortest Remaining Time First (SRTF) CPU  Scheduling algorithm 
in C  
*/

#include <stdio.h>
#include <limits.h>

typedef struct Process 
{
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
} process;

int main() 
{
    int n, completed = 0, currentTime = 0, minIndex;
    float totalWT = 0, totalTAT = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    process p[n];

    for (int i = 0; i < n; i++) 
    {
        printf("Enter arrival time for process %d : ", i + 1);
        scanf("%d", &p[i].arrivalTime);
        printf("Enter burst time for process %d : ", i + 1);
        scanf("%d", &p[i].burstTime);
        p[i].id = i + 1;
        p[i].remainingTime = p[i].burstTime;
    }

    printf("\nGantt Chart:\n");
    int lastProcess = -1;

    while (completed != n) 
    {
        int shortest = -1;
        int minRemaining = INT_MAX;

        for (int i = 0; i < n; i++) 
        {
            if (p[i].arrivalTime <= currentTime && p[i].remainingTime > 0 && p[i].remainingTime < minRemaining) {
                minRemaining = p[i].remainingTime;
                shortest = i;
            }
        }

        if (shortest == -1) 
        {
            currentTime++; // idle CPU
            continue;
        }

        if (lastProcess != shortest) 
        {
            printf("| P%d ", p[shortest].id);
            lastProcess = shortest;
        }

        p[shortest].remainingTime--;
        currentTime++;

        if (p[shortest].remainingTime == 0) 
        {
            completed++;
            p[shortest].completionTime = currentTime;
            p[shortest].turnaroundTime = p[shortest].completionTime - p[shortest].arrivalTime;
            p[shortest].waitingTime = p[shortest].turnaroundTime - p[shortest].burstTime;

            totalWT += p[shortest].waitingTime;
            totalTAT += p[shortest].turnaroundTime;
        }
    }

    printf("|\n");

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) 
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].arrivalTime, p[i].burstTime, 
               p[i].completionTime, p[i].turnaroundTime, p[i].waitingTime);
    }

    printf("\nAverage Turnaround Time: %.2f", totalTAT / n);
    printf("\nAverage Waiting Time: %.2f\n", totalWT / n);

    return 0;
}
/*
Enter number of processes: 4
Enter arrival time for process 1 : 0
Enter burst time for process 1 : 7
Enter arrival time for process 2 : 2
Enter burst time for process 2 : 4
Enter arrival time for process 3 : 4
Enter burst time for process 3 : 1
Enter arrival time for process 4 : 5
Enter burst time for process 4 : 4

Gantt Chart:
| P1 | P2 | P3 | P2 | P4 | P1 |

Process AT      BT      CT      TAT     WT
P1      0       7       16      16      9
P2      2       4       7       5       1
P3      4       1       5       1       0
P4      5       4       11      6       2

Average Turnaround Time: 7.00
Average Waiting Time: 3.00
*/