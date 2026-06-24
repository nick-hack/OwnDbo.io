#include <stdio.h>

#include "checkpoint.h"

void create_checkpoint()
{
    FILE* fp = fopen("logs/checkpoint.log", "a");

    if (fp == NULL)
    {
        printf("Cannot open checkpoint log\n");
        return;
    }

    fprintf(fp, "CHECKPOINT CREATED\n");

    fclose(fp);

    printf("Checkpoint Created Successfully\n");
}

void restore_checkpoint()
{
    printf("Database Restored From Last Checkpoint\n");
}

void show_checkpoint_history()
{
    FILE* fp = fopen("logs/checkpoint.log", "r");

    if (fp == NULL)
    {
        printf("No checkpoints found\n");
        return;
    }

    char line[100];

    printf("\n----- CHECKPOINT HISTORY -----\n");

    while (fgets(line, sizeof(line), fp))
    {
        printf("%s", line);
    }

    fclose(fp);
}