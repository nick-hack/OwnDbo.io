#ifndef CBO_H
#define CBO_H

typedef struct
{
    int tableScanCost;

    int indexScanCost;

    char bestPlan[50];

} CostAnalysis;

void estimate_table_scan_cost(int rows);

void estimate_index_scan_cost(int rows);

void choose_best_plan();

void show_cost_analysis();

#endif