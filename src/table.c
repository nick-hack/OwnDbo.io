#include <stdio.h>
#include <string.h>

#include "table.h"

void create_table(const char* tableName)
{
    FILE* fp = fopen("data/tables.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open tables.db\n");
        return;
    }

    Table table;

    strcpy(table.tableName,tableName);

    fwrite(&table,sizeof(Table),1,fp);

    fclose(fp);

    printf("Table %s created\n",tableName);
}

void show_tables()
{
    FILE* fp = fopen("data/tables.db","rb");

    if(fp == NULL)
    {
        printf("No tables found\n");
        return;
    }

    Table table;

    printf("\n----- TABLES -----\n\n");

    while(fread(&table,sizeof(Table),1,fp))
    {
        printf("%s\n",table.tableName);
    }

    fclose(fp);
}

void describe_table(const char* tableName)
{
    FILE* fp = fopen("data/tables.db","rb");

    if(fp == NULL)
    {
        printf("No tables found\n");
        return;
    }

    Table table;

    while(fread(&table,sizeof(Table),1,fp))
    {
        if(strcmp(table.tableName,tableName)==0)
        {
            printf("\nTable Name : %s\n",
                   table.tableName);

            fclose(fp);

            return;
        }
    }

    printf("Table not found\n");

    fclose(fp);
}

void drop_table(const char* tableName)
{
    FILE* fp = fopen("data/tables.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    Table table;

    while(fread(&table,sizeof(Table),1,fp))
    {
        if(strcmp(table.tableName,tableName)!=0)
        {
            fwrite(&table,sizeof(Table),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/tables.db");

    rename("data/temp.db","data/tables.db");

    printf("Table %s dropped\n",tableName);
}