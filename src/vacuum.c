#include <stdio.h>

#include "vacuum.h"

static int vacuumRunning = 0;

void start_vacuum()
{
    vacuumRunning = 1;

    FILE* fp = fopen("logs/vacuum.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Vacuum Started\n");

        fclose(fp);
    }

    printf("Vacuum Started\n");
}

void compact_database()
{
    if(!vacuumRunning)
    {
        printf("Vacuum is not running\n");

        return;
    }

    FILE* fp = fopen("logs/vacuum.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Database Compacted\n");

        fclose(fp);
    }

    printf("Database Compacted\n");
}

void reclaim_free_pages()
{
    if(!vacuumRunning)
    {
        printf("Vacuum is not running\n");

        return;
    }

    FILE* fp = fopen("logs/vacuum.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Free Pages Reclaimed\n");

        fclose(fp);
    }

    printf("Free Pages Reclaimed\n");
}

void stop_vacuum()
{
    vacuumRunning = 0;

    FILE* fp = fopen("logs/vacuum.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Vacuum Stopped\n");

        fclose(fp);
    }

    printf("Vacuum Stopped\n");
}

void show_vacuum_status()
{
    printf("\n----- VACUUM STATUS -----\n");

    if(vacuumRunning)
    {
        printf("Status : RUNNING\n");
    }
    else
    {
        printf("Status : STOPPED\n");
    }
}