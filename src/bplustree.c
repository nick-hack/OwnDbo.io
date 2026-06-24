#include <stdio.h>
#include <stdlib.h>

#include "bplustree.h"

BPlusNode* head = NULL;

void bplus_insert(int key)
{
    BPlusNode* newNode =
        (BPlusNode*)malloc(sizeof(BPlusNode));

    newNode->key = key;
    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
        return;
    }

    if(key < head->key)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    BPlusNode* current = head;

    while(current->next != NULL &&
          current->next->key < key)
    {
        current = current->next;
    }

    newNode->next = current->next;

    current->next = newNode;
}

void bplus_search(int key)
{
    BPlusNode* current = head;

    while(current != NULL)
    {
        if(current->key == key)
        {
            printf("Key %d found\n", key);
            return;
        }

        current = current->next;
    }

    printf("Key %d not found\n", key);
}

void bplus_display()
{
    BPlusNode* current = head;

    while(current != NULL)
    {
        printf("%d ", current->key);

        if(current->next != NULL)
        {
            printf("<-> ");
        }

        current = current->next;
    }

    printf("\n");
}