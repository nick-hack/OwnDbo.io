#include <stdio.h>

#include "threadpool.h"

WorkerThread workers[MAX_THREADS];

void initialize_thread_pool()
{
    int i;

    for(i = 0; i < MAX_THREADS; i++)
    {
        workers[i].threadId = i + 1;

        workers[i].busy = 0;
    }

    printf("Thread Pool Initialized\n");
}

int assign_task()
{
    int i;

    for(i = 0; i < MAX_THREADS; i++)
    {
        if(workers[i].busy == 0)
        {
            workers[i].busy = 1;

            printf("Task assigned to Thread %d\n",
                   workers[i].threadId);

            return workers[i].threadId;
        }
    }

    printf("No available threads\n");

    return -1;
}

void finish_task(int threadId)
{
    int i;

    for(i = 0; i < MAX_THREADS; i++)
    {
        if(workers[i].threadId == threadId)
        {
            workers[i].busy = 0;

            printf("Thread %d completed task\n",
                   threadId);

            return;
        }
    }

    printf("Thread not found\n");
}

void show_thread_status()
{
    int i;

    printf("\n----- THREAD STATUS -----\n\n");

    for(i = 0; i < MAX_THREADS; i++)
    {
        printf("Thread %d : %s\n",
               workers[i].threadId,
               workers[i].busy ? "BUSY" : "FREE");
    }
}