#ifndef ROW_H
#define ROW_H

typedef struct
{
    int id;

    char name[50];

    int age;

} Row;

void insert_row(
        int id,
        const char* name,
        int age);

void select_rows();

void update_row(
        int id,
        int newAge);

void delete_row(int id);

#endif