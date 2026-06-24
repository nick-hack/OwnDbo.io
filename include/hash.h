#ifndef HASH_H
#define HASH_H

#define TABLE_SIZE 10

typedef struct Node
{
    char key[50];
    char value[50];

    struct Node* next;

} Node;

void hash_insert(const char* key, const char* value);

void hash_search(const char* key);

void hash_delete(const char* key);

void hash_display();

#endif