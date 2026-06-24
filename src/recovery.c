#include <stdio.h>

#include "recovery.h"

void recover_database()
{
    FILE* walFile = fopen("logs/wal.log", "r");

    if (walFile == NULL)
    {
        printf("No WAL file found\n");
        return;
    }

    FILE* recoveryFile = fopen("logs/recovery.log", "a");

    char line[200];

    while (fgets(line, sizeof(line), walFile))
    {
        fprintf(recoveryFile, "Recovered : %s", line);
    }

    fclose(walFile);
    fclose(recoveryFile);

    printf("Database Recovery Complete\n");
}

void checkpoint()
{
    FILE* recoveryFile = fopen("logs/recovery.log", "a");

    fprintf(recoveryFile, "\nCHECKPOINT CREATED\n");

    fclose(recoveryFile);

    printf("Checkpoint Created\n");
}

void show_recovery_log()
{
    FILE* recoveryFile = fopen("logs/recovery.log", "r");

    if (recoveryFile == NULL)
    {
        printf("Recovery log not found\n");
        return;
    }

    char line[200];

    while (fgets(line, sizeof(line), recoveryFile))
    {
        printf("%s", line);
    }

    fclose(recoveryFile);
}