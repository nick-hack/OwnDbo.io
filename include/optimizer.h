#ifndef OPTIMIZER_H
#define OPTIMIZER_H

void estimate_cost(int recordCount);

void choose_scan_method(int recordCount);

void optimizer_show_plan(int recordCount);

#endif