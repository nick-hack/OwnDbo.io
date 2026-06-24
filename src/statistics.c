#include <stdio.h>

#include "statistics.h"
#include "query.h"

#define PAGE_SIZE 4096

void stats_record_count()
{
    FILE* fp = fopen("data/query.db","rb");

    if(fp == NULL)
    {
        printf("Record Count : 0\n");
        return;
    }

    QueryRecord record;

    int count = 0;

    while(fread(&record,sizeof(QueryRecord),1,fp))
    {
        count++;
    }

    fclose(fp);

    printf("Record Count : %d\n",count);
}

void stats_database_size()
{
    FILE* fp = fopen("data/query.db","rb");

    if(fp == NULL)
    {
        printf("Database Size : 0 bytes\n");
        return;
    }

    fseek(fp,0,SEEK_END);

    long size = ftell(fp);

    fclose(fp);

    printf("Database Size : %ld bytes\n",size);
}

void stats_page_count()
{
    FILE* fp = fopen("data/query.db","rb");

    if(fp == NULL)
    {
        printf("Page Count : 0\n");
        return;
    }

    fseek(fp,0,SEEK_END);

    long size = ftell(fp);

    fclose(fp);

    long pages = (size + PAGE_SIZE - 1) / PAGE_SIZE;

    printf("Page Count : %ld\n",pages);
}

void stats_show()
{
    printf("\n----- DATABASE STATISTICS -----\n\n");

    stats_record_count();

    stats_database_size();

    stats_page_count();
}