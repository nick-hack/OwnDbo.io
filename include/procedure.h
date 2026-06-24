#ifndef PROCEDURE_H
#define PROCEDURE_H

typedef struct
{
    char procedureName[50];
    char query[256];

} Procedure;

void create_procedure(
        const char* procedureName,
        const char* query);

void execute_procedure(
        const char* procedureName);

void show_procedures();

void drop_procedure(
        const char* procedureName);

#endif