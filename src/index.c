#include <stdio.h>
#include <string.h>

#include "index.h"

void create_index(
        const char* indexName,
        const char* tableName,
        const char* columnName)
{
    FILE* fp = fopen("data/indexes.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open indexes.db\n");
        return;
    }

    Index index;

    strcpy(index.indexName,indexName);

    strcpy(index.tableName,tableName);

    strcpy(index.columnName,columnName);

    fwrite(&index,sizeof(Index),1,fp);

    fclose(fp);

    printf("Index %s created\n",indexName);
}

void show_indexes()
{
    FILE* fp = fopen("data/indexes.db","rb");

    if(fp == NULL)
    {
        printf("No indexes found\n");
        return;
    }

    Index index;

    printf("\n----- INDEXES -----\n\n");

    while(fread(&index,sizeof(Index),1,fp))
    {
        printf("Index  : %s\n",
               index.indexName);

        printf("Table  : %s\n",
               index.tableName);

        printf("Column : %s\n\n",
               index.columnName);
    }

    fclose(fp);
}

void search_index(
        const char* indexName)
{
    FILE* fp = fopen("data/indexes.db","rb");

    if(fp == NULL)
    {
        printf("No indexes found\n");
        return;
    }

    Index index;

    while(fread(&index,sizeof(Index),1,fp))
    {
        if(strcmp(index.indexName,indexName)==0)
        {
            printf("\nIndex Found\n");

            printf("Index  : %s\n",
                   index.indexName);

            printf("Table  : %s\n",
                   index.tableName);

            printf("Column : %s\n",
                   index.columnName);

            fclose(fp);

            return;
        }
    }

    printf("Index not found\n");

    fclose(fp);
}

void drop_index(
        const char* indexName)
{
    FILE* fp = fopen("data/indexes.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    Index index;

    while(fread(&index,sizeof(Index),1,fp))
    {
        if(strcmp(index.indexName,indexName)!=0)
        {
            fwrite(&index,sizeof(Index),1,temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/indexes.db");

    rename("data/temp.db","data/indexes.db");

    printf("Index %s dropped\n",indexName);
}