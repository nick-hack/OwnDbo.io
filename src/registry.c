#include<stdio.h>
#include<string.h>

#include "registry.h"

void reg_set(const char* key, const char* value)
{
    FILE* fp = fopen("data/registry.db", "a");

    if(fp == NULL)
    {
        printf("Cannot open registry.db\n");
        return;
    }

    fprintf(fp,"%s=%s\n",key,value);

    fclose(fp);
}

void reg_get(const char* key)
{
    FILE* fp = fopen("data/registry.db","r");

    if(fp == NULL)
    {
        printf("Registry not found\n");
        return;
    }

    char line[100];

    while(fgets(line,sizeof(line),fp))
    {
        if(strncmp(line,key,strlen(key))==0)
        {
            printf("%s",line);
            break;
        }
    }

    fclose(fp);
}

void reg_delete(const char* key)
{
    FILE* fp=fopen("data/registry.db","r");

    FILE* temp=fopen("data/temp.db","w");

    char line[100];
    char currentKey[50];
    char currentValue[50];

    while(fgets(line,sizeof(line),fp))
    {
        sscanf(line,"%49[^=]=%49s",currentKey,currentValue);

        if(strcmp(currentKey,key)!=0)
        {
            fprintf(temp,"%s",line);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/registry.db");

    rename("data/temp.db","data/registry.db");
}

void reg_list()
{
    FILE* fp=fopen("data/registry.db","r");

    if(fp==NULL)
    {
        printf("Registry empty\n");
        return;
    }

    char line[100];

    while(fgets(line,sizeof(line),fp))
    {
        printf("%s",line);
    }

    fclose(fp);
}