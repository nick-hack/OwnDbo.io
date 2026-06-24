#include <stdio.h>

#include "wal.h"

void wal_write(const char* operation)
{
    FILE* fp = fopen("logs/wal.log","a");

    if(fp == NULL)
    {
        printf("Cannot open wal.log\n");
        return;
    }

    fprintf(fp,"%s\n",operation);

    fclose(fp);

    printf("WAL Entry Added\n");
}

void wal_show()
{
    FILE* fp = fopen("logs/wal.log","r");

    if(fp == NULL)
    {
        printf("No WAL records\n");
        return;
    }

    char line[200];

    while(fgets(line,sizeof(line),fp))
    {
        printf("%s",line);
    }

    fclose(fp);
}

void wal_clear()
{
    FILE* fp = fopen("logs/wal.log","w");

    fclose(fp);

    printf("WAL Cleared\n");
}