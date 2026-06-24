#include <stdio.h>
#include <string.h>

#include "query.h"

void db_insert(
    int id,
    const char* key,
    const char* value)
{
    FILE* fp = fopen("data/query.db", "ab");

    if(fp == NULL)
    {
        printf("Cannot open query.db\n");
        return;
    }

    QueryRecord record;

    record.id = id;

    strcpy(record.key,key);

    strcpy(record.value,value);

    fwrite(&record,sizeof(QueryRecord),1,fp);

    fclose(fp);

    printf("Record inserted\n");
}

void db_select(int id)
{
    FILE* fp = fopen("data/query.db","rb");

    if(fp == NULL)
    {
        return;
    }

    QueryRecord record;

    while(fread(&record,sizeof(QueryRecord),1,fp))
    {
        if(record.id == id)
        {
            printf("\nID    : %d\n",record.id);

            printf("Key   : %s\n",record.key);

            printf("Value : %s\n",record.value);

            fclose(fp);

            return;
        }
    }

    printf("Record not found\n");

    fclose(fp);
}

void db_update(
    int id,
    const char* newValue)
{
    FILE* fp = fopen("data/query.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    QueryRecord record;

    while(fread(&record,sizeof(QueryRecord),1,fp))
    {
        if(record.id == id)
        {
            strcpy(record.value,newValue);
        }

        fwrite(&record,sizeof(QueryRecord),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("data/query.db");

    rename("data/temp.db","data/query.db");

    printf("Record updated\n");
}

void db_delete(int id)
{
    FILE* fp = fopen("data/query.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    QueryRecord record;

    while(fread(&record,sizeof(QueryRecord),1,fp))
    {
        if(record.id != id)
        {
            fwrite(&record,sizeof(QueryRecord),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("data/query.db");

    rename("data/temp.db","data/query.db");

    printf("Record deleted\n");
}

void db_list()
{
    FILE* fp = fopen("data/query.db","rb");

    if(fp == NULL)
    {
        return;
    }

    QueryRecord record;

    printf("\n----- RECORDS -----\n");

    while(fread(&record,sizeof(QueryRecord),1,fp))
    {
        printf("\nID    : %d\n",record.id);

        printf("Key   : %s\n",record.key);

        printf("Value : %s\n",record.value);
    }

    fclose(fp);
}


// void execute_query(const char* query)
// {
//     if(strncmp(query,"INSERT",6)==0)
//     {
//         db_insert(
//                 1,
//                 "NAME",
//                 "ANIKET");
//     }

//     else if(strncmp(query,"SELECT",6)==0)
//     {
//         db_list();
//     }

//     else if(strncmp(query,"UPDATE",6)==0)
//     {
//         db_update(
//                 1,
//                 "ADMIN");
//     }

//     else if(strncmp(query,"DELETE",6)==0)
//     {
//         db_delete(1);
//     }

//     else if(strncmp(query,"CREATE TABLE",12)==0)
//     {
//         printf("Table created.\n");
//     }

//     else
//     {
//         printf("Unknown SQL command.\n");
//     }
// }