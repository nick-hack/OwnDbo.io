#ifndef PLANNER_H
#define PLANNER_H

typedef struct
{
    char query[256];

    char accessMethod[50];

    int estimatedCost;

} ExecutionPlan;

void create_execution_plan(
        const char* query);

void choose_index_scan();

void choose_table_scan();

void show_execution_plan();

#endif