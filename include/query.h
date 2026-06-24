#ifndef QUERY_H
#define QUERY_H

typedef struct
{
    int id;

    char key[50];

    char value[50];

} QueryRecord;


/* CRUD */

void db_insert(
        int id,
        const char* key,
        const char* value);

void db_select(int id);

void db_update(
        int id,
        const char* newValue);

void db_delete(int id);

void db_list();


/* SQL Dispatcher */

void execute_query(const char* query);

#endif