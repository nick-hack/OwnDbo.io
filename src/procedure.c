#include <stdio.h>
#include <string.h>

#include "procedure.h"

void create_procedure(
        const char* procedureName,
        const char* query)
{
    FILE* fp = fopen("data/procedures.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open procedures.db\n");
        return;
    }

    Procedure procedure;

    strcpy(procedure.procedureName,
           procedureName);

    strcpy(procedure.query,
           query);

    fwrite(
        &procedure,
        sizeof(Procedure),
        1,
        fp);

    fclose(fp);

    printf("Procedure %s created\n",
           procedureName);
}

void execute_procedure(
        const char* procedureName)
{
    FILE* fp = fopen("data/procedures.db","rb");

    if(fp == NULL)
    {
        printf("No procedures found\n");
        return;
    }

    Procedure procedure;

    while(
        fread(
            &procedure,
            sizeof(Procedure),
            1,
            fp))
    {
        if(
            strcmp(
                procedure.procedureName,
                procedureName) == 0)
        {
            printf("\nExecuting Procedure\n");

            printf(
                "Procedure : %s\n",
                procedure.procedureName);

            printf(
                "Query     : %s\n",
                procedure.query);

            fclose(fp);

            return;
        }
    }

    printf("Procedure not found\n");

    fclose(fp);
}

void show_procedures()
{
    FILE* fp = fopen("data/procedures.db","rb");

    if(fp == NULL)
    {
        printf("No procedures found\n");
        return;
    }

    Procedure procedure;

    printf("\n----- PROCEDURES -----\n\n");

    while(
        fread(
            &procedure,
            sizeof(Procedure),
            1,
            fp))
    {
        printf(
            "Procedure : %s\n",
            procedure.procedureName);

        printf(
            "Query     : %s\n\n",
            procedure.query);
    }

    fclose(fp);
}

void drop_procedure(
        const char* procedureName)
{
    FILE* fp = fopen("data/procedures.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    Procedure procedure;

    while(
        fread(
            &procedure,
            sizeof(Procedure),
            1,
            fp))
    {
        if(
            strcmp(
                procedure.procedureName,
                procedureName) != 0)
        {
            fwrite(
                &procedure,
                sizeof(Procedure),
                1,
                temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/procedures.db");

    rename(
        "data/temp.db",
        "data/procedures.db");

    printf(
        "Procedure %s dropped\n",
        procedureName);
}