#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hash.h"

Node* hashTable[TABLE_SIZE] = { NULL };

int hash_function(const char* key)
{
    int sum = 0;

    while (*key)
    {
        sum += *key;
        key++;
    }

    return sum % TABLE_SIZE;
}

void hash_insert(const char* key, const char* value)
{
    int index = hash_function(key);

    Node* newNode = (Node*)malloc(sizeof(Node));

    strcpy(newNode->key, key);
    strcpy(newNode->value, value);

    newNode->next = hashTable[index];

    hashTable[index] = newNode;
}

void hash_search(const char* key)
{
    int index = hash_function(key);

    Node* current = hashTable[index];

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            printf("\nFound\n");
            printf("%s = %s\n", current->key, current->value);
            return;
        }

        current = current->next;
    }

    printf("\nKey not found\n");
}

void hash_delete(const char* key)
{
    int index = hash_function(key);

    Node* current = hashTable[index];
    Node* previous = NULL;

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            if (previous == NULL)
            {
                hashTable[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            free(current);

            printf("\nDeleted %s\n", key);

            return;
        }

        previous = current;
        current = current->next;
    }

    printf("\nKey not found\n");
}

void hash_display()
{
    int i;

    for (i = 0; i < TABLE_SIZE; i++)
    {
        printf("\nBucket %d\n", i);

        Node* current = hashTable[i];

        while (current != NULL)
        {
            printf("%s = %s\n", current->key, current->value);

            current = current->next;
        }
    }
}