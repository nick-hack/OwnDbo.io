#include <stdio.h>

#include "logger.h"

void write_log(const char* message)
{
    FILE* fp = fopen("logs/database.log", "a");

    if (fp == NULL)
    {
        printf("Cannot open log file\n");
        return;
    }

    fprintf(fp, "%s\n", message);

    fclose(fp);
}

void show_logs()
{
    FILE* fp = fopen("logs/database.log", "r");

    if (fp == NULL)
    {
        printf("No logs found\n");
        return;
    }

    char line[200];

    while (fgets(line, sizeof(line), fp))
    {
        printf("%s", line);
    }

    fclose(fp);
}