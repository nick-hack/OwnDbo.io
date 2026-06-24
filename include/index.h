#ifndef INDEX_H
#define INDEX_H

typedef struct
{
    char indexName[50];

    char tableName[50];

    char columnName[50];

} Index;

void create_index(
        const char* indexName,
        const char* tableName,
        const char* columnName);

void drop_index(
        const char* indexName);

void search_index(
        const char* indexName);

void show_indexes();

#endif