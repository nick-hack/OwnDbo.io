#include <stdio.h>
#include <string.h>

#include "planner.h"

ExecutionPlan plan;

void create_execution_plan(
        const char* query)
{
    strcpy(
        plan.query,
        query);

    strcpy(
        plan.accessMethod,
        "UNKNOWN");

    plan.estimatedCost = 0;

    printf(
        "Execution plan created\n");
}

void choose_index_scan()
{
    strcpy(
        plan.accessMethod,
        "INDEX SCAN");

    plan.estimatedCost = 5;

    printf(
        "Optimizer selected INDEX SCAN\n");
}

void choose_table_scan()
{
    strcpy(
        plan.accessMethod,
        "TABLE SCAN");

    plan.estimatedCost = 100;

    printf(
        "Optimizer selected TABLE SCAN\n");
}

void show_execution_plan()
{
    printf("\n----- EXECUTION PLAN -----\n\n");

    printf(
        "Query         : %s\n",
        plan.query);

    printf(
        "Access Method : %s\n",
        plan.accessMethod);

    printf(
        "Estimated Cost: %d\n",
        plan.estimatedCost);

    FILE* fp = fopen(
                "logs/planner.log",
                "a");

    if(fp != NULL)
    {
        fprintf(
            fp,
            "%s | %s | Cost=%d\n",
            plan.query,
            plan.accessMethod,
            plan.estimatedCost);

        fclose(fp);
    }
}