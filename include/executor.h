#ifndef EXECUTOR_H
#define EXECUTOR_H

void execute_insert(
    int id,
    const char* key,
    const char* value);

void execute_select(int id);

void execute_update(
    int id,
    const char* value);

void execute_delete(int id);

#endif