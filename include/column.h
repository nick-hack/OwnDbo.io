#ifndef COLUMN_H
#define COLUMN_H

typedef struct
{
    char tableName[50];

    char columnName[50];

    char dataType[20];

} Column;

void add_column(
        const char* tableName,
        const char* columnName,
        const char* dataType);

void show_columns(const char* tableName);

void describe_table_schema(
        const char* tableName);

void drop_column(
        const char* tableName,
        const char* columnName);

#endif