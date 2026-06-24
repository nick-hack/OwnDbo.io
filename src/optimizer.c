#include <stdio.h>

#include "optimizer.h"

void estimate_cost(int recordCount)
{
    printf("\nEstimated Rows : %d\n",recordCount);

    if(recordCount < 100)
    {
        printf("Estimated Cost : LOW\n");
    }
    else if(recordCount < 1000)
    {
        printf("Estimated Cost : MEDIUM\n");
    }
    else
    {
        printf("Estimated Cost : HIGH\n");
    }
}

void choose_scan_method(int recordCount)
{
    printf("\nExecution Method : ");

    if(recordCount < 100)
    {
        printf("FULL TABLE SCAN\n");
    }
    else
    {
        printf("B+ TREE INDEX SCAN\n");
    }
}

void optimizer_show_plan(int recordCount)
{
    printf("\n----- QUERY PLAN -----\n");

    estimate_cost(recordCount);

    choose_scan_method(recordCount);
}