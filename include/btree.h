#ifndef BTREE_H
#define BTREE_H

typedef struct BTreeNode
{
    int key;

    struct BTreeNode* left;

    struct BTreeNode* right;

} BTreeNode;

BTreeNode* create_node(int key);

BTreeNode* btree_insert(BTreeNode* root, int key);

BTreeNode* btree_search(BTreeNode* root, int key);

void btree_display(BTreeNode* root);

#endif