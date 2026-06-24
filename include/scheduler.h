#ifndef SCHEDULER_H
#define SCHEDULER_H

#define MAX_JOBS 10

typedef struct
{
    int jobId;

    char jobName[50];

    int running;

} Job;

void schedule_job(
        int jobId,
        const char* jobName);

void run_job(int jobId);

void stop_job(int jobId);

void show_jobs();

#endif