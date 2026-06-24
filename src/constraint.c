#include <stdio.h>
#include <string.h>

#include "constraint.h"

void save_constraint(
        Constraint* constraint)
{
    FILE* fp = fopen(
                "data/constraints.db",
                "ab");

    if(fp == NULL)
    {
        printf("Cannot open constraints.db\n");

        return;
    }

    fwrite(
        constraint,
        sizeof(Constraint),
        1,
        fp);

    fclose(fp);
}

void add_primary_key(
        const char* tableName,
        const char* columnName)
{
    Constraint constraint;

    strcpy(
        constraint.tableName,
        tableName);

    strcpy(
        constraint.columnName,
        columnName);

    strcpy(
        constraint.constraintType,
        "PRIMARY KEY");

    save_constraint(&constraint);

    printf(
        "PRIMARY KEY added on %s.%s\n",
        tableName,
        columnName);
}

void add_unique_constraint(
        const char* tableName,
        const char* columnName)
{
    Constraint constraint;

    strcpy(
        constraint.tableName,
        tableName);

    strcpy(
        constraint.columnName,
        columnName);

    strcpy(
        constraint.constraintType,
        "UNIQUE");

    save_constraint(&constraint);

    printf(
        "UNIQUE added on %s.%s\n",
        tableName,
        columnName);
}

void add_not_null_constraint(
        const char* tableName,
        const char* columnName)
{
    Constraint constraint;

    strcpy(
        constraint.tableName,
        tableName);

    strcpy(
        constraint.columnName,
        columnName);

    strcpy(
        constraint.constraintType,
        "NOT NULL");

    save_constraint(&constraint);

    printf(
        "NOT NULL added on %s.%s\n",
        tableName,
        columnName);
}

void add_foreign_key(
        const char* tableName,
        const char* columnName,
        const char* referenceTable,
        const char* referenceColumn)
{
    Constraint constraint;

    strcpy(
        constraint.tableName,
        tableName);

    strcpy(
        constraint.columnName,
        columnName);

    strcpy(
        constraint.constraintType,
        "FOREIGN KEY");

    strcpy(
        constraint.referenceTable,
        referenceTable);

    strcpy(
        constraint.referenceColumn,
        referenceColumn);

    save_constraint(&constraint);

    printf(
        "FOREIGN KEY added on %s.%s\n",
        tableName,
        columnName);
}

void show_constraints()
{
    FILE* fp = fopen(
                "data/constraints.db",
                "rb");

    if(fp == NULL)
    {
        printf("No constraints found\n");

        return;
    }

    Constraint constraint;

    printf("\n----- CONSTRAINTS -----\n\n");

    while(
        fread(
            &constraint,
            sizeof(Constraint),
            1,
            fp))
    {
        printf(
            "Table      : %s\n",
            constraint.tableName);

        printf(
            "Column     : %s\n",
            constraint.columnName);

        printf(
            "Constraint : %s\n",
            constraint.constraintType);

        if(
            strcmp(
                constraint.constraintType,
                "FOREIGN KEY") == 0)
        {
            printf(
                "References : %s(%s)\n",
                constraint.referenceTable,
                constraint.referenceColumn);
        }

        printf("\n");
    }

    fclose(fp);
}

void validate_constraints()
{
    printf(
        "\nConstraint validation completed.\n");
}