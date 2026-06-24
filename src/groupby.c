#include <stdio.h>

#include "groupby.h"
#include "row.h"

#define MAX_GROUPS 100

typedef struct
{
    int age;
    int count;
    int sumId;
} Group;

void group_count_by_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Group groups[MAX_GROUPS];

    int groupCount = 0;

    Row row;

    while(fread(&row,sizeof(Row),1,fp))
    {
        int found = 0;

        int i;

        for(i=0;i<groupCount;i++)
        {
            if(groups[i].age == row.age)
            {
                groups[i].count++;

                found = 1;

                break;
            }
        }

        if(!found)
        {
            groups[groupCount].age = row.age;

            groups[groupCount].count = 1;

            groups[groupCount].sumId = row.id;

            groupCount++;
        }
    }

    fclose(fp);

    printf("\n----- GROUP BY AGE -----\n\n");

    int i;

    for(i=0;i<groupCount;i++)
    {
        printf("AGE = %d, COUNT(*) = %d\n",
                groups[i].age,
                groups[i].count);
    }
}

void group_sum_id_by_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("No rows found\n");
        return;
    }

    Group groups[MAX_GROUPS];

    int groupCount = 0;

    Row row;

    while(fread(&row,sizeof(Row),1,fp))
    {
        int found = 0;

        int i;

        for(i=0;i<groupCount;i++)
        {
            if(groups[i].age == row.age)
            {
                groups[i].sumId += row.id;

                found = 1;

                break;
            }
        }

        if(!found)
        {
            groups[groupCount].age = row.age;

            groups[groupCount].count = 1;

            groups[groupCount].sumId = row.id;

            groupCount++;
        }
    }

    fclose(fp);

    printf("\n----- SUM(ID) GROUP BY AGE -----\n\n");

    int i;

    for(i=0;i<groupCount;i++)
    {
        printf("AGE = %d, SUM(ID) = %d\n",
                groups[i].age,
                groups[i].sumId);
    }
}