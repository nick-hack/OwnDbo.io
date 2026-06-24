#ifndef CONSTRAINT_H
#define CONSTRAINT_H

typedef struct
{
    char tableName[50];

    char columnName[50];

    char constraintType[30];

    char referenceTable[50];

    char referenceColumn[50];

} Constraint;

void add_primary_key(
        const char* tableName,
        const char* columnName);

void add_unique_constraint(
        const char* tableName,
        const char* columnName);

void add_not_null_constraint(
        const char* tableName,
        const char* columnName);

void add_foreign_key(
        const char* tableName,
        const char* columnName,
        const char* referenceTable,
        const char* referenceColumn);

void show_constraints();

void validate_constraints();

#endif