#include <stdio.h>

#include "executor.h"
#include "query.h"

void execute_insert(
    int id,
    const char* key,
    const char* value)
{
    printf("Execution Engine : INSERT\n");

    db_insert(id,key,value);
}

void execute_select(int id)
{
    printf("Execution Engine : SELECT\n");

    if(id == 0)
    {
        db_list();
    }
    else
    {
        db_select(id);
    }
}

void execute_update(
    int id,
    const char* value)
{
    printf("Execution Engine : UPDATE\n");

    db_update(id,value);
}

void execute_delete(int id)
{
    printf("Execution Engine : DELETE\n");

    db_delete(id);
}