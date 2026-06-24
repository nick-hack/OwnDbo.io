#include <stdio.h>
#include <string.h>

#include "column.h"

void add_column(
        const char* tableName,
        const char* columnName,
        const char* dataType)
{
    FILE* fp = fopen("data/columns.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open columns.db\n");
        return;
    }

    Column column;

    strcpy(column.tableName,tableName);

    strcpy(column.columnName,columnName);

    strcpy(column.dataType,dataType);

    fwrite(&column,sizeof(Column),1,fp);

    fclose(fp);

    printf("%s.%s added\n",
            tableName,
            columnName);
}

void show_columns(const char* tableName)
{
    FILE* fp = fopen("data/columns.db","rb");

    if(fp == NULL)
    {
        printf("No columns found\n");
        return;
    }

    Column column;

    printf("\nColumns of %s\n\n",tableName);

    while(fread(&column,sizeof(Column),1,fp))
    {
        if(strcmp(column.tableName,tableName)==0)
        {
            printf("%-15s %-10s\n",
                    column.columnName,
                    column.dataType);
        }
    }

    fclose(fp);
}

void describe_table_schema(
        const char* tableName)
{
    show_columns(tableName);
}

void drop_column(
        const char* tableName,
        const char* columnName)
{
    FILE* fp = fopen("data/columns.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    Column column;

    while(fread(&column,sizeof(Column),1,fp))
    {
        if(
            strcmp(column.tableName,tableName)!=0 ||
            strcmp(column.columnName,columnName)!=0)
        {
            fwrite(&column,sizeof(Column),1,temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/columns.db");

    rename("data/temp.db",
           "data/columns.db");

    printf("%s.%s removed\n",
            tableName,
            columnName);
}