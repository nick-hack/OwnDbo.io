#ifndef BPLUSTREE_H
#define BPLUSTREE_H

#define ORDER 4

typedef struct BPlusNode
{
    int key;

    struct BPlusNode* next;

} BPlusNode;

void bplus_insert(int key);

void bplus_search(int key);

void bplus_display();

#endif