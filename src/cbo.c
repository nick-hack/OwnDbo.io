#include <stdio.h>
#include <string.h>

#include "cbo.h"

CostAnalysis cost;

void estimate_table_scan_cost(int rows)
{
    cost.tableScanCost = rows;

    printf(
        "Table Scan Cost = %d\n",
        cost.tableScanCost);
}

void estimate_index_scan_cost(int rows)
{
    cost.indexScanCost = rows / 10;

    if(cost.indexScanCost == 0)
    {
        cost.indexScanCost = 1;
    }

    printf(
        "Index Scan Cost = %d\n",
        cost.indexScanCost);
}

void choose_best_plan()
{
    if(cost.indexScanCost < cost.tableScanCost)
    {
        strcpy(
            cost.bestPlan,
            "INDEX SCAN");
    }
    else
    {
        strcpy(
            cost.bestPlan,
            "TABLE SCAN");
    }

    printf(
        "Best Plan Selected : %s\n",
        cost.bestPlan);
}

void show_cost_analysis()
{
    printf("\n----- COST ANALYSIS -----\n\n");

    printf(
        "Table Scan Cost : %d\n",
        cost.tableScanCost);

    printf(
        "Index Scan Cost : %d\n",
        cost.indexScanCost);

    printf(
        "Best Plan       : %s\n",
        cost.bestPlan);

    FILE* fp = fopen(
                "logs/cbo.log",
                "a");

    if(fp != NULL)
    {
        fprintf(
            fp,
            "Table=%d Index=%d Plan=%s\n",
            cost.tableScanCost,
            cost.indexScanCost,
            cost.bestPlan);

        fclose(fp);
    }
}