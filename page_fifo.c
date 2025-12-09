/*
Write a program to simulate the  First In First Out (FIFO) page replacement algorithms.
*/
#include <stdio.h>

int main() 
{
    int pages[50], frames[10];
    int n, f;
    int i, j, k;
    int pageFaults = 0, next = 0;
    int found;

    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter the page reference string: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }
    printf("Enter number of frames: ");
    scanf("%d", &f);

    for(i = 0; i < f; i++)
    {
        frames[i] = -1;
    }
    
    printf("\nPage Reference String:\n");
    for(i = 0; i < n; i++)
    {
        printf("%d ", pages[i]);
    }
    

    for(i = 0; i < n; i++) 
    {
        found = 0;

        for(j = 0; j < f; j++) 
        {
            if(frames[j] == pages[i]) 
            {
                found = 1;
                break;
            }
        }

        if(found == 0) 
        {
            frames[next] = pages[i];
            next = (next + 1) % f;
            pageFaults++;

            printf("Page %d -> Page Fault\n", pages[i]);
        } 
        else 
        {
            printf("Page %d -> No Fault\n", pages[i]);
        }

        printf("Frames: ");
        for(k = 0; k < f; k++) 
        {
            if(frames[k] == -1)
            {
                printf("- ");
            }
            else
            {
                printf("%d ", frames[k]);
            }
        }
        printf("\n\n");
    }

    printf("Total Page Faults = %d\n", pageFaults);
    return 0;
}

/*
Enter number of pages: 12
Enter the page reference string:
2
3
2
1
5
2
4
5
3
2
5
2
Enter number of frames: 3

Page Reference String:
2 3 2 1 5 2 4 5 3 2 5 2 

Page 2 -> Page Fault
Frames: 2 - -

Page 3 -> Page Fault
Frames: 2 3 -

Page 2 -> No Fault
Frames: 2 3 -

Page 1 -> Page Fault
Frames: 2 3 1

Page 5 -> Page Fault
Frames: 5 3 1

Page 2 -> Page Fault
Frames: 5 2 1

Page 4 -> Page Fault
Frames: 5 2 4

Page 5 -> No Fault
Frames: 5 2 4

Page 3 -> Page Fault
Frames: 3 2 4

Page 2 -> No Fault
Frames: 3 2 4

Page 5 -> Page Fault
Frames: 3 5 4

Page 2 -> Page Fault
Frames: 3 5 2

Total Page Faults = 9
*/