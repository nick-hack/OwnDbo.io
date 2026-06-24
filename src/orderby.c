#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "orderby.h"
#include "row.h"

#define MAX_ROWS 100

static int compare_id(const void* a, const void* b)
{
    Row* r1 = (Row*)a;
    Row* r2 = (Row*)b;

    return r1->id - r2->id;
}

static int compare_name(const void* a, const void* b)
{
    Row* r1 = (Row*)a;
    Row* r2 = (Row*)b;

    return strcmp(r1->name, r2->name);
}

static int compare_age(const void* a, const void* b)
{
    Row* r1 = (Row*)a;
    Row* r2 = (Row*)b;

    return r2->age - r1->age;
}

void sort_by_id()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row rows[MAX_ROWS];

    int count = 0;

    while(fread(&rows[count],sizeof(Row),1,fp))
    {
        count++;
    }

    fclose(fp);

    qsort(rows,count,sizeof(Row),compare_id);

    printf("\n----- ORDER BY ID -----\n\n");

    int i;

    for(i=0;i<count;i++)
    {
        printf("%d %s %d\n",
               rows[i].id,
               rows[i].name,
               rows[i].age);
    }
}

void sort_by_name()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row rows[MAX_ROWS];

    int count = 0;

    while(fread(&rows[count],sizeof(Row),1,fp))
    {
        count++;
    }

    fclose(fp);

    qsort(rows,count,sizeof(Row),compare_name);

    printf("\n----- ORDER BY NAME -----\n\n");

    int i;

    for(i=0;i<count;i++)
    {
        printf("%d %s %d\n",
               rows[i].id,
               rows[i].name,
               rows[i].age);
    }
}

void sort_by_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Row rows[MAX_ROWS];

    int count = 0;

    while(fread(&rows[count],sizeof(Row),1,fp))
    {
        count++;
    }

    fclose(fp);

    qsort(rows,count,sizeof(Row),compare_age);

    printf("\n----- ORDER BY AGE DESC -----\n\n");

    int i;

    for(i=0;i<count;i++)
    {
        printf("%d %s %d\n",
               rows[i].id,
               rows[i].name,
               rows[i].age);
    }
}