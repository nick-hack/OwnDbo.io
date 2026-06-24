#include <stdio.h>

#include "row.h"
#include "where.h"

void filter_equal(int id)
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row row;

    printf("\n----- WHERE ID = %d -----\n\n",id);

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.id == id)
        {
            printf("ID   : %d\n",row.id);
            printf("NAME : %s\n",row.name);
            printf("AGE  : %d\n\n",row.age);
        }
    }

    fclose(fp);
}

void filter_greater(int age)
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row row;

    printf("\n----- WHERE AGE > %d -----\n\n",age);

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.age > age)
        {
            printf("ID   : %d\n",row.id);
            printf("NAME : %s\n",row.name);
            printf("AGE  : %d\n\n",row.age);
        }
    }

    fclose(fp);
}

void filter_less(int age)
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row row;

    printf("\n----- WHERE AGE < %d -----\n\n",age);

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.age < age)
        {
            printf("ID   : %d\n",row.id);
            printf("NAME : %s\n",row.name);
            printf("AGE  : %d\n\n",row.age);
        }
    }

    fclose(fp);
}