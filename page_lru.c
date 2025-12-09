/*
To implement the Least Recently Used (LRU) page replacement algorithm for memory management.
*/

#include <stdio.h>

int main()
{
    int pages[50], frames[10], counter[10];
    int n, f, pageFaults = 0, time = 0;
    int flag1, flag2, i, j, pos, temp;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }
    printf("Enter number of frames: ");
    scanf("%d", &f);

    for (i = 0; i < f; i++)
    {
        frames[i] = -1;
    }
    for (i = 0; i < n; i++)
    {
        flag1 = flag2 = 0;
        for (j = 0; j < f; j++)
        {
            if (frames[j] == pages[i])
            {
                time++;
                counter[j] = time; 
                flag1 = flag2 = 1;
                break;
            }
        }
        
        if (flag1 == 0)
        {
            for (j = 0; j < f; j++)
            {
                if (frames[j] == -1)
                {
                    time++;
                    pageFaults++;
                    frames[j] = pages[i];
                    counter[j] = time;
                    flag2 = 1;
                    break;
                }
            }
        }

        if (flag2 == 0)
        {
            pos = 0;
            for (j = 1; j < f; j++)
            {
                if (counter[j] < counter[pos])
                {
                    pos = j;
                }
            }
            time++;
            pageFaults++;
            frames[pos] = pages[i];
            counter[pos] = time;
        }

        printf("\nAfter inserting page %d: ", pages[i]);
        for (j = 0; j < f; j++)
        {
            if (frames[j] != -1)
            {
                printf("%d ", frames[j]);
            }
            else
            {
                printf("- ");
            }
        }
    }

    printf("\n\nTotal Page Faults = %d\n", pageFaults);
    return 0;
}

/*
Enter number of pages: 12
Enter page reference string: 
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

After inserting page 2: 2 - -
After inserting page 3: 2 3 -
After inserting page 2: 2 3 -
After inserting page 1: 2 3 1
After inserting page 5: 2 5 1
After inserting page 2: 2 5 1
After inserting page 4: 2 5 4
After inserting page 5: 2 5 4
After inserting page 3: 3 5 4
After inserting page 2: 3 5 2
After inserting page 5: 3 5 2
After inserting page 2: 3 5 2

Total Page Faults = 7
*/