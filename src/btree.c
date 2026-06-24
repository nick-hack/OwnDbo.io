#include <stdio.h>
#include <stdlib.h>

#include "btree.h"

BTreeNode* create_node(int key)
{
    BTreeNode* node = (BTreeNode*)malloc(sizeof(BTreeNode));

    node->key = key;

    node->left = NULL;

    node->right = NULL;

    return node;
}

BTreeNode* btree_insert(BTreeNode* root, int key)
{
    if(root == NULL)
    {
        return create_node(key);
    }

    if(key < root->key)
    {
        root->left = btree_insert(root->left,key);
    }
    else if(key > root->key)
    {
        root->right = btree_insert(root->right,key);
    }

    return root;
}

BTreeNode* btree_search(BTreeNode* root,int key)
{
    if(root == NULL)
    {
        return NULL;
    }

    if(root->key == key)
    {
        return root;
    }

    if(key < root->key)
    {
        return btree_search(root->left,key);
    }

    return btree_search(root->right,key);
}

void btree_display(BTreeNode* root)
{
    if(root == NULL)
    {
        return;
    }

    btree_display(root->left);

    printf("%d ",root->key);

    btree_display(root->right);
}