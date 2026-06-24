#include <stdio.h>

#include "backup.h"

void backup_database()
{
    FILE* source = fopen("data/database.db", "rb");

    if(source == NULL)
    {
        printf("database.db not found\n");
        return;
    }

    FILE* destination = fopen("backup/backup.db", "wb");

    char buffer[4096];

    size_t bytesRead;

    while((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0)
    {
        fwrite(buffer, 1, bytesRead, destination);
    }

    fclose(source);

    fclose(destination);

    FILE* logFile = fopen("logs/backup.log", "a");

    fprintf(logFile, "DATABASE BACKUP CREATED\n");

    fclose(logFile);

    printf("Backup completed successfully\n");
}

void restore_database()
{
    FILE* source = fopen("backup/backup.db", "rb");

    if(source == NULL)
    {
        printf("backup.db not found\n");
        return;
    }

    FILE* destination = fopen("data/database.db", "wb");

    char buffer[4096];

    size_t bytesRead;

    while((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0)
    {
        fwrite(buffer, 1, bytesRead, destination);
    }

    fclose(source);

    fclose(destination);

    printf("Database restored successfully\n");
}

void show_backup_history()
{
    FILE* fp = fopen("logs/backup.log", "r");

    if(fp == NULL)
    {
        printf("No backup history found\n");
        return;
    }

    char line[100];

    printf("\n----- BACKUP HISTORY -----\n");

    while(fgets(line, sizeof(line), fp))
    {
        printf("%s", line);
    }

    fclose(fp);
}