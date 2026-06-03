/*
Author : Sampada Kelkar
Roll No:2540
Date : 2/3/25
----AVL Tree----

Structure :
AVL Tree is a self-balancing binary search tree
Each node has :
1. info -> data of treeElementType
2. height -> height of the node
3. left -> pointer to left child
4. right -> pointer to right child
AVLTree is a type AVLTreeType which stores address of root node. If tree is empty == AVLTree is null.
Tree maintains balance with AVL properties: |height(left) - height(right)| <= 1.

------OPERATIONS---------

1. AVLTreeType createTree();
    Purpose: create a new empty tree
    Precondition: none
    Input: none
    Output: AVLTree (AVLTreeType)
    Postcondition : an empty tree is created (AVLTree = null)

2. AVLTreeType destroyTree(AVLTreeType tree);
    Purpose: delete all nodes from tree
    Precondition: tree should exist
    Input: tree of AVLTreeType
    Output: tree(AVLTreeType)
    Postcondition : all allocated memory is freed and tree becomes empty

3. AVLTreeType insertElement(AVLTreeType tree, treeElementType newElement);
    Purpose: Inserts a new element into tree maintaining balance
    Precondition: tree should exist
    Input: tree of AVLTreeType , and newElement (treeElementType)
    Output: tree of AVLTreeType
    Postcondition : new element is inserted and tree is balanced

4. AVLTreeType deleteElement(AVLTreeType tree, treeElementType element);
    Purpose: delete a specified element from tree maintaining balance
    Precondition: tree should exist
    Input: tree of AVLTreeType , and element(treeElementType)
    Output: tree of AVLTreeType
    Postcondition : specified element is deleted and tree is balanced

5. void traverseTree(AVLTreeType tree);
   Purpose : Traverse and display all elements of tree in inorder
   Precondition : tree should exist
   Input : tree(AVLTreeType)
   Output : None
   Postcondition : All elements are displayed in inorder sequence

6. treeElementType retrieveElement(AVLTreeType tree, treeElementType element)
   Purpose : Search and retrieve a specific element
   Precondition : tree should exist
   Input : tree (AVLTreeType), element (treeElementType)
   Output : element (treeElementType)
   Postcondition : Element is returned if found, otherwise failure indication
*/

// Code

#ifndef AVL_H
#define AVL_H

typedef int treeElementType;

typedef struct avlNode{
    treeElementType info;
    int height;
    struct avlNode *left;
    struct avlNode *right;
} avlNode;

typedef avlNode* AVLTreeType;

AVLTreeType createTree();
AVLTreeType destroyTree(AVLTreeType tree);
AVLTreeType insertElement(AVLTreeType tree, treeElementType newElement);
AVLTreeType deleteElement(AVLTreeType tree, treeElementType element);
void traverseTree(AVLTreeType tree);
treeElementType retrieveElement(AVLTreeType tree, treeElementType element);

#endif

