#include <stdio.h>

#include "bgwriter.h"

static int bgwriterRunning = 0;

void start_background_writer()
{
    bgwriterRunning = 1;

    FILE* fp = fopen("logs/bgwriter.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Background Writer Started\n");

        fclose(fp);
    }

    printf("Background Writer Started\n");
}

void flush_dirty_pages()
{
    if(!bgwriterRunning)
    {
        printf("Background Writer is not running\n");

        return;
    }

    FILE* fp = fopen("logs/bgwriter.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Dirty Pages Flushed\n");

        fclose(fp);
    }

    printf("Dirty Pages Flushed To Disk\n");
}

void stop_background_writer()
{
    bgwriterRunning = 0;

    FILE* fp = fopen("logs/bgwriter.log", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "Background Writer Stopped\n");

        fclose(fp);
    }

    printf("Background Writer Stopped\n");
}

void show_bgwriter_status()
{
    printf("\n----- BACKGROUND WRITER -----\n");

    if(bgwriterRunning)
    {
        printf("Status : RUNNING\n");
    }
    else
    {
        printf("Status : STOPPED\n");
    }
}