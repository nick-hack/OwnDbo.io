#include <stdio.h>
#include <string.h>

#include "storage.h"

void save_config(const char* key, const char* value)
{
    FILE* fp = fopen("data/config.db", "a");

    if (fp == NULL)
    {
        printf("Cannot open config.db\n");
        return;
    }

    fprintf(fp, "%s=%s\n", key, value);

    fclose(fp);
}

void get_config(const char* key)
{
    FILE* fp = fopen("data/config.db", "r");

    if (fp == NULL)
    {
        printf("Cannot open config.db\n");
        return;
    }

    char line[100];

    while (fgets(line, sizeof(line), fp))
    {
        if (strncmp(line, key, strlen(key)) == 0)
        {
            printf("%s", line);
            break;
        }
    }

    fclose(fp);
}

void update_config(const char* key, const char* newValue)
{
    FILE* fp = fopen("data/config.db", "r");

    if (fp == NULL)
    {
        printf("Cannot open config.db\n");
        return;
    }

    FILE* temp = fopen("data/temp.db", "w");

    char line[100];

    while (fgets(line, sizeof(line), fp))
    {
        char currentKey[50];
        char currentValue[50];

        sscanf(line, "%49[^=]=%49s", currentKey, currentValue);

        if (strcmp(currentKey, key) == 0)
        {
            fprintf(temp, "%s=%s\n", key, newValue);
        }
        else
        {
            fprintf(temp, "%s", line);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/config.db");
    rename("data/temp.db", "data/config.db");
}

void delete_config(const char* key)
{
    FILE* fp = fopen("data/config.db", "r");

    if (fp == NULL)
    {
        printf("Cannot open config.db\n");
        return;
    }

    FILE* temp = fopen("data/temp.db", "w");

    char line[100];

    while (fgets(line, sizeof(line), fp))
    {
        char currentKey[50];
        char currentValue[50];

        sscanf(line, "%49[^=]=%49s", currentKey, currentValue);

        if (strcmp(currentKey, key) != 0)
        {
            fprintf(temp, "%s", line);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/config.db");
    rename("data/temp.db", "data/config.db");
}