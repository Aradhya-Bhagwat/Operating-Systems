/*
Write a program using fork to create a child process. The parent process should sort
elements in ascending order and child process should sort elements in descending order.
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void sortAsc(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - 1; j++)
        {
            if (arr[j] > arr[j+1])
            {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void sortDesc(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - 1; j++)
        {
            if (arr[j] < arr[j+1])
            {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main()
{
    int size;
    int arr[100];
    printf("Enter number of elements in array : ");
    scanf("%d", &size);
    for (int i = 0; i < size; i++)
    {
        printf("Enter the %d element : ", i+1);
        scanf("%d", &arr[i]);
    }

    pid_t num_pid = fork();
    if (num_pid < 0)
    {
        printf("Fork failed");
        exit(1);
    }
    else if (num_pid == 0)
    {
        printf("\nChild Process ID: %d\n", getpid());
        sortDesc(arr, size);
        printf("Child Descending Array: ");
        for (int i = 0; i < size; i++)
        {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }
    else
    {
        wait(NULL); 
        printf("\nParent Process ID: %d\n", getpid());
        sortAsc(arr, size);
        printf("Parent Ascending Array: ");
        for (int i = 0; i < size; i++)
        {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }
    return 0;
}

/*
Enter number of elements in array : 5
Enter the 1 element : 12
Enter the 2 element : 56
Enter the 3 element : 89
Enter the 4 element : 4
Enter the 5 element : 25

Child Process ID: 6707
Child Descending Array: 89 56 25 12 4 

Parent Process ID: 6706
Parent Ascending Array: 4 12 25 56 89 
*/