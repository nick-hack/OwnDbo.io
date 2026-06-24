#include <stdio.h>
#include <string.h>

#include "scheduler.h"

Job jobs[MAX_JOBS];

int jobCount = 0;

void schedule_job(
        int jobId,
        const char* jobName)
{
    jobs[jobCount].jobId = jobId;

    strcpy(jobs[jobCount].jobName,
           jobName);

    jobs[jobCount].running = 0;

    jobCount++;

    printf("Job %s scheduled\n",
            jobName);
}

void run_job(int jobId)
{
    int i;

    for(i=0;i<jobCount;i++)
    {
        if(jobs[i].jobId == jobId)
        {
            jobs[i].running = 1;

            printf("Job %s started\n",
                    jobs[i].jobName);

            return;
        }
    }
}

void stop_job(int jobId)
{
    int i;

    for(i=0;i<jobCount;i++)
    {
        if(jobs[i].jobId == jobId)
        {
            jobs[i].running = 0;

            printf("Job %s stopped\n",
                    jobs[i].jobName);

            return;
        }
    }
}

void show_jobs()
{
    int i;

    printf("\n----- JOBS -----\n\n");

    for(i=0;i<jobCount;i++)
    {
        printf("Job ID : %d\n",
               jobs[i].jobId);

        printf("Name   : %s\n",
               jobs[i].jobName);

        printf("Status : %s\n\n",
               jobs[i].running ?
               "RUNNING" :
               "STOPPED");
    }
}