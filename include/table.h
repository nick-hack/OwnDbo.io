#ifndef TABLE_H
#define TABLE_H

typedef struct
{
    char tableName[50];

} Table;

void create_table(const char* tableName);

void drop_table(const char* tableName);

void show_tables();

void describe_table(const char* tableName);

#endif