/*
Author : Sampada Kelkar
Roll No:2540
Date : 10/3/25
----Red-Black Tree----

Structure : 
Red-Black Tree is a self-balancing binary search tree
Each node has :
1. info -> data of treeElementType
2. color -> RED or BLACK
3. left -> pointer to left child
4. right -> pointer to right child
5. parent -> pointer to parent node
RBTree is a type RBTreeType which stores address of root node. If tree is empty == RBTree is null.
Tree maintains balance with red-black properties.

------OPERATIONS---------

1. RBTreeType createTree();
    Purpose: create a new empty tree
    Precondition: none
    Input: none
    Output: RBTree (RBTreeType)
    Postcondition : an empty tree is created (RBTree = null)

2. RBTreeType destroyTree(RBTreeType tree);
    Purpose: delete all nodes from tree
    Precondition: tree should exist
    Input: tree of RBTreeType
    Output: tree(RBTreeType)
    Postcondition : all allocated memory is freed and tree becomes empty

3. RBTreeType insertElement(RBTreeType tree, treeElementType newElement);
    Purpose: Inserts a new element into tree maintaining balance
    Precondition: tree should exist
    Input: tree of RBTreeType , and newElement (treeElementType) 
    Output: tree of RBTreeType
    Postcondition : new element is inserted and tree is balanced

4. RBTreeType deleteElement(RBTreeType tree, treeElementType element);
    Purpose: delete a specified element from tree maintaining balance
    Precondition: tree should exist
    Input: tree of RBTreeType , and element(treeElementType) 
    Output: tree of RBTreeType
    Postcondition : specified element is deleted and tree is balanced

5. void traverseTree(RBTreeType tree);
   Purpose : Traverse and display all elements of tree in inorder
   Precondition : tree should exist
   Input : tree(RBTreeType)
   Output : None
   Postcondition : All elements are displayed in inorder sequence

6. treeElementType retrieveElement(RBTreeType tree, treeElementType element)
   Purpose : Search and retrieve a specific element
   Precondition : tree should exist
   Input : tree (RBTreeType), element (treeElementType)
   Output : element (treeElementType)
   Postcondition : Element is returned if found, otherwise failure indication
*/

// Code

#ifndef RB_TREE_H
#define RB_TREE_H

typedef int treeElementType;

typedef enum {RED, BLACK} Color;

typedef struct rbNode{
    treeElementType info;
    Color color;
    struct rbNode *left;
    struct rbNode *right;
    struct rbNode *parent;
} rbNode;

typedef rbNode* RBTreeType;

RBTreeType createTree();
RBTreeType destroyTree(RBTreeType tree);
RBTreeType insertElement(RBTreeType tree, treeElementType newElement);
RBTreeType deleteElement(RBTreeType tree, treeElementType element);
void traverseTree(RBTreeType tree);
treeElementType retrieveElement(RBTreeType tree, treeElementType element);

#endif