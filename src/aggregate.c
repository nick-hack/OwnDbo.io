#include <stdio.h>

#include "aggregate.h"
#include "row.h"

void count_rows()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("COUNT(*) = 0\n");
        return;
    }

    Row row;

    int count = 0;

    while(fread(&row,sizeof(Row),1,fp))
    {
        count++;
    }

    fclose(fp);

    printf("COUNT(*) = %d\n",count);
}

void sum_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("SUM(AGE) = 0\n");
        return;
    }

    Row row;

    int sum = 0;

    while(fread(&row,sizeof(Row),1,fp))
    {
        sum += row.age;
    }

    fclose(fp);

    printf("SUM(AGE) = %d\n",sum);
}

void avg_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("AVG(AGE) = 0\n");
        return;
    }

    Row row;

    int sum = 0;
    int count = 0;

    while(fread(&row,sizeof(Row),1,fp))
    {
        sum += row.age;
        count++;
    }

    fclose(fp);

    if(count == 0)
    {
        printf("AVG(AGE) = 0\n");
        return;
    }

    printf("AVG(AGE) = %.2f\n",
           (float)sum / count);
}

void min_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("MIN(AGE) = 0\n");
        return;
    }

    Row row;

    if(!fread(&row,sizeof(Row),1,fp))
    {
        fclose(fp);
        return;
    }

    int min = row.age;

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.age < min)
        {
            min = row.age;
        }
    }

    fclose(fp);

    printf("MIN(AGE) = %d\n",min);
}

void max_age()
{
    FILE* fp = fopen("data/rows.db","rb");

    if(fp == NULL)
    {
        printf("MAX(AGE) = 0\n");
        return;
    }

    Row row;

    if(!fread(&row,sizeof(Row),1,fp))
    {
        fclose(fp);
        return;
    }

    int max = row.age;

    while(fread(&row,sizeof(Row),1,fp))
    {
        if(row.age > max)
        {
            max = row.age;
        }
    }

    fclose(fp);

    printf("MAX(AGE) = %d\n",max);
}