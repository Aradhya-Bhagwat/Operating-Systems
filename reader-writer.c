/*
To implement readers-writers problem.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t mutex;
sem_t wrt;
int readcount = 0;

void* reader(void* arg) 
{
    int id = (int)(long)arg;   
    for (int i = 0; i < 3; i++)   
    {
        sem_wait(&mutex);
        readcount++;
        if (readcount == 1) 
        {
            sem_wait(&wrt);   
        }
        sem_post(&mutex);

        printf("Reader %d is reading (iteration %d)\n", id, i+1);
        sleep(1); 
        printf("Reader %d finished reading (iteration %d)\n", id, i+1);

        sem_wait(&mutex);
        readcount--;
        if (readcount == 0) 
        {
            sem_post(&wrt);   
        }
        sem_post(&mutex);
    }
    return NULL;
}

void* writer(void* arg) 
{
    int id = (int)(long)arg;   
    for (int i = 0; i < 3; i++)   
    {
        sem_wait(&wrt);        
        printf("Writer %d is writing (iteration %d)\n", id, i+1);
        sleep(2); 
        printf("Writer %d finished writing (iteration %d)\n", id, i+1);
        sem_post(&wrt);
    }
    return NULL;
}

int main() 
{
    pthread_t r[5], w[5];
    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    for (int i = 0; i < 5; i++) 
    {
        pthread_create(&r[i], NULL, reader, (void*)(long)i);
        pthread_create(&w[i], NULL, writer, (void*)(long)i);
    }

    for (int i = 0; i < 5; i++) 
    {
        pthread_join(r[i], NULL);
        pthread_join(w[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&wrt);

    return 0;
}

/*
Reader 0 is reading (iteration 1)
Reader 2 is reading (iteration 1)
Writer 0 is writing (iteration 1)
Writer 1 is writing (iteration 1)
Reader 1 is reading (iteration 1)
Reader 3 is reading (iteration 1)
Writer 3 is writing (iteration 1)
Reader 4 is reading (iteration 1)
Writer 2 is writing (iteration 1)
Writer 4 is writing (iteration 1)
Reader 0 finished reading (iteration 1)
Reader 1 finished reading (iteration 1)
Reader 1 is reading (iteration 2)
Reader 4 finished reading (iteration 1)
Reader 3 finished reading (iteration 1)
Reader 2 finished reading (iteration 1)
Reader 3 is reading (iteration 2)
Reader 2 is reading (iteration 2)
Reader 4 is reading (iteration 2)
Reader 0 is reading (iteration 2)
Writer 0 finished writing (iteration 1)
Writer 0 is writing (iteration 2)
Writer 1 finished writing (iteration 1)
Writer 2 finished writing (iteration 1)
Writer 3 finished writing (iteration 1)
Writer 3 is writing (iteration 2)
Writer 1 is writing (iteration 2)
Writer 2 is writing (iteration 2)
Writer 4 finished writing (iteration 1)
Writer 4 is writing (iteration 2)
Reader 1 finished reading (iteration 2)
Reader 1 is reading (iteration 3)
Reader 2 finished reading (iteration 2)
Reader 2 is reading (iteration 3)
Reader 3 finished reading (iteration 2)
Reader 4 finished reading (iteration 2)
Reader 4 is reading (iteration 3)
Reader 3 is reading (iteration 3)
Reader 0 finished reading (iteration 2)
Reader 0 is reading (iteration 3)
Reader 2 finished reading (iteration 3)
Reader 3 finished reading (iteration 3)
Reader 1 finished reading (iteration 3)
Reader 4 finished reading (iteration 3)
Reader 0 finished reading (iteration 3)
Writer 3 finished writing (iteration 2)
Writer 3 is writing (iteration 3)
Writer 4 finished writing (iteration 2)
Writer 4 is writing (iteration 3)
Writer 0 finished writing (iteration 2)
Writer 0 is writing (iteration 3)
Writer 1 finished writing (iteration 2)
Writer 1 is writing (iteration 3)
Writer 2 finished writing (iteration 2)
Writer 2 is writing (iteration 3)
Writer 3 finished writing (iteration 3)
Writer 4 finished writing (iteration 3)
Writer 0 finished writing (iteration 3)
Writer 2 finished writing (iteration 3)
Writer 1 finished writing (iteration 3)
*/