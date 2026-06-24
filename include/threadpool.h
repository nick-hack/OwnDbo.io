#ifndef THREADPOOL_H
#define THREADPOOL_H

#define MAX_THREADS 4

typedef struct
{
    int threadId;

    int busy;

} WorkerThread;

void initialize_thread_pool();

int assign_task();

void finish_task(int threadId);

void show_thread_status();

#endif