#include <stdio.h>
#include <string.h>

#include "row.h"

void insert_row(
        int id,
        const char* name,
        int age)
{
    FILE* fp = fopen("data/rows.db","ab");

    if(fp == NULL)
    {
        printf("Cannot open rows.db\n");
        return;
    }

    Row row;

    row.id = id;

    strcpy(row.name,name);

    row.age = age;

    fwrite(&row,sizeof(Row),1,fp);

    fclose(fp);

    printf("Row inserted\n");
}

void select_rows()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row row;

    printf("\n----- ROWS -----\n\n");

    while(fread(&row,sizeof(Row),1,fp))
    {
        printf("ID   : %d\n",row.id);

        printf("NAME : %s\n",row.name);

        printf("AGE  : %d\n\n",row.age);
    }

    fclose(fp);
}

void update_row(
        int id,
        int newAge)
{
    FILE* fp = fopen("data/rows.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    Row row;

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.id == id)
        {
            row.age = newAge;
        }

        fwrite(&row,sizeof(Row),1,temp);
    }

    fclose(fp);

    fclose(temp);

    remove("data/rows.db");

    rename("data/temp.db","data/rows.db");

    printf("Row updated\n");
}

void delete_row(int id)
{
    FILE* fp = fopen("data/rows.db","rb");

    FILE* temp = fopen("data/temp.db","wb");

    Row row;

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.id != id)
        {
            fwrite(&row,sizeof(Row),1,temp);
        }
    }

    fclose(fp);

    fclose(temp);

    remove("data/rows.db");

    rename("data/temp.db","data/rows.db");

    printf("Row deleted\n");
}