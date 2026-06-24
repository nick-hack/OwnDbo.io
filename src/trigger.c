#include <stdio.h>
#include <string.h>

#include "trigger.h"

void create_trigger(
        const char* triggerName,
        const char* event,
        const char* tableName,
        const char* action)
{
    FILE* fp = fopen("data/triggers.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open triggers.db\n");

        return;
    }

    Trigger trigger;

    strcpy(trigger.triggerName,triggerName);

    strcpy(trigger.event,event);

    strcpy(trigger.tableName,tableName);

    strcpy(trigger.action,action);

    fwrite(
        &trigger,
        sizeof(Trigger),
        1,
        fp);

    fclose(fp);

    printf("Trigger %s created\n",
           triggerName);
}

void execute_trigger(
        const char* event,
        const char* tableName)
{
    FILE* fp = fopen("data/triggers.db","rb");

    if(fp == NULL)
    {
        printf("No triggers found\n");

        return;
    }

    Trigger trigger;

    while(
        fread(
            &trigger,
            sizeof(Trigger),
            1,
            fp))
    {
        if(
            strcmp(trigger.event,event)==0 &&
            strcmp(trigger.tableName,tableName)==0)
        {
            printf("\nTrigger Fired\n");

            printf("Trigger : %s\n",
                   trigger.triggerName);

            printf("Action  : %s\n",
                   trigger.action);

            FILE* logFile = fopen(
                            "logs/trigger.log",
                            "a");

            if(logFile != NULL)
            {
                fprintf(
                    logFile,
                    "%s fired on %s\n",
                    trigger.triggerName,
                    tableName);

                fclose(logFile);
            }
        }
    }

    fclose(fp);
}

void show_triggers()
{
    FILE* fp = fopen("data/triggers.db","rb");

    if(fp == NULL)
    {
        printf("No triggers found\n");

        return;
    }

    Trigger trigger;

    printf("\n----- TRIGGERS -----\n\n");

    while(
        fread(
            &trigger,
            sizeof(Trigger),
            1,
            fp))
    {
        printf("Name   : %s\n",
               trigger.triggerName);

        printf("Event  : %s\n",
               trigger.event);

        printf("Table  : %s\n",
               trigger.tableName);

        printf("Action : %s\n\n",
               trigger.action);
    }

    fclose(fp);
}

void drop_trigger(
        const char* triggerName)
{
    FILE* fp = fopen(
                "data/triggers.db",
                "rb");

    FILE* temp = fopen(
                "data/temp.db",
                "wb");

    Trigger trigger;

    while(
        fread(
            &trigger,
            sizeof(Trigger),
            1,
            fp))
    {
        if(
            strcmp(
                trigger.triggerName,
                triggerName)!=0)
        {
            fwrite(
                &trigger,
                sizeof(Trigger),
                1,
                temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/triggers.db");

    rename(
        "data/temp.db",
        "data/triggers.db");

    printf("Trigger %s dropped\n",
           triggerName);
}